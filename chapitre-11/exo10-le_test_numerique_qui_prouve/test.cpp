#include "NKXR/NKXR.h"
#include "NKLogger/NkLog.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace nkentseu;
using namespace nkentseu::xr;

namespace {

	constexpr int kTrames = 10;

	struct Releve {
		int trame = 0;
		long long instant = 0;
		int image = 0;
		int x = 0;
		int y = 0;
	};

	int EnMillieme(float32 metres) {
		const double milli = double(metres) * 1000.0;
		return int(milli >= 0.0 ? milli + 0.5 : milli - 0.5);
	}

	long long Absolu(long long v) {
		return v < 0 ? -v : v;
	}

	NkXrSession *OuvrirSession(bool casque) {
		NkXrSessionDesc desc;
		desc.window = nullptr;
		desc.simulator.poseFixed = true;
		desc.simulator.yawDegrees = 17.f;
		desc.simulator.pitchDegrees = -10.f;
		desc.simulator.position = { 0.30f, 1.70f, 1.20f };
		desc.backend = casque ? NkXrBackendType::NK_XR_BACKEND_OPENXR
							  : NkXrBackendType::NK_XR_BACKEND_SIMULATOR;
		NkXrSession *session = NkXrSession::Create(desc);
		if (session == nullptr && casque) {
			logger.Warn("[test] casque indisponible : repli sur le SIMULATEUR");
			desc.backend = NkXrBackendType::NK_XR_BACKEND_SIMULATOR;
			session = NkXrSession::Create(desc);
		}
		return session;
	}

	int Relever(bool casque, const char *chemin) {
		NkXrSession *session = OuvrirSession(casque);
		if (session == nullptr) {
			logger.Error("[test] aucune session");
			return 2;
		}
		logger.Infof("[test] backend demande : %s | systeme : %s\n", casque ? "CASQUE" : "SIMULATEUR",
					 session->GetSystemInfo().systemName);

		if (!session->Begin()) {
			logger.Error("[test] Begin refuse");
			return 3;
		}

		NkXrSwapchain *chaines[NK_XR_EYE_COUNT] = { nullptr, nullptr };
		for (uint32 e = 0; e < NK_XR_EYE_COUNT; ++e) {
			NkXrSwapchainDesc sc;
			sc.width = 640u;
			sc.height = 720u;
			sc.imageCount = 2u;
			sc.eye = NkXrEye(e);
			chaines[e] = session->CreateSwapchain(sc);
			if (chaines[e] == nullptr) {
				return 4;
			}
		}

		FILE *fichier = std::fopen(chemin, "w");
		if (fichier == nullptr) {
			logger.Error("[test] impossible d'ecrire le releve");
			return 5;
		}

		NkXrSpace stage(NkXrSpaceType::NK_XR_SPACE_STAGE);
		for (int trame = 1; trame <= kTrames; ++trame) {
			const NkXrTime avant = NkXrSession::Now();
			NkXrFrameState etat;
			if (!session->WaitFrame(etat) || !session->BeginFrame()) {
				logger.Error("[test] WaitFrame ou BeginFrame refuse");
				std::fclose(fichier);
				return 6;
			}

			NkXrView vues[NK_XR_EYE_COUNT];
			if (!session->LocateViews(stage, etat.predictedDisplayTime, vues)) {
				logger.Error("[test] LocateViews refuse");
				std::fclose(fichier);
				return 7;
			}

			uint32 index[NK_XR_EYE_COUNT] = { 0u, 0u };
			for (uint32 e = 0; e < NK_XR_EYE_COUNT; ++e) {
				chaines[e]->AcquireImage(index[e]);
				chaines[e]->ReleaseImage();
			}

			NkXrLayerProjection couche;
			couche.space = NkXrSpaceType::NK_XR_SPACE_STAGE;
			for (uint32 e = 0; e < NK_XR_EYE_COUNT; ++e) {
				couche.views[e].pose.position = vues[e].position;
				couche.views[e].pose.orientation = vues[e].orientation;
				couche.views[e].fov = vues[e].fov;
				couche.views[e].swapchain = chaines[e];
				couche.views[e].imageIndex = chaines[e]->GetLastReleasedIndex();
			}
			NkXrFrameEndInfo fin;
			fin.displayTime = etat.predictedDisplayTime;
			fin.projection = &couche;
			if (!session->EndFrame(fin)) {
				logger.Error("[test] EndFrame refuse");
				std::fclose(fichier);
				return 8;
			}

			const long long instant = (long long)((etat.predictedDisplayTime - avant) / 1000);
			std::fprintf(fichier, "trame : %d, instant : %lld, image : %u, x : %d, y : %d\n", trame, instant,
						 (unsigned)index[0], EnMillieme(vues[0].position.x), EnMillieme(vues[0].position.y));
		}
		std::fclose(fichier);

		for (uint32 e = 0; e < NK_XR_EYE_COUNT; ++e) {
			session->DestroySwapchain(chaines[e]);
		}
		session->RequestExit();
		session->End();
		NkXrSession::Destroy(session);
		return 0;
	}

	int Lire(const char *chemin, Releve *sortie) {
		FILE *fichier = std::fopen(chemin, "r");
		if (fichier == nullptr) {
			return 0;
		}
		char ligne[256];
		int n = 0;
		while (n < kTrames && std::fgets(ligne, sizeof(ligne), fichier) != nullptr) {
			Releve r;
			if (std::sscanf(ligne, "trame : %d, instant : %lld, image : %d, x : %d, y : %d", &r.trame, &r.instant,
							&r.image, &r.x, &r.y) == 5) {
				sortie[n++] = r;
			}
		}
		std::fclose(fichier);
		return n;
	}

	int Comparer() {
		Releve a[kTrames];
		Releve b[kTrames];
		const int na = Lire("valeurs-sim.txt", a);
		const int nb = Lire("valeurs-autre.txt", b);
		if (na != kTrames || nb != kTrames) {
			logger.Errorf("[test] releves incomplets : %d et %d lignes\n", na, nb);
			return 2;
		}
		FILE *fichier = std::fopen("comparaison.txt", "w");
		if (fichier == nullptr) {
			return 3;
		}
		for (int i = 0; i < kTrames; ++i) {
			std::fprintf(fichier, "trame : %d, ecart instant : %lld, ecart image : %lld, ecart x : %lld, ecart y : %lld\n",
						 a[i].trame, Absolu(a[i].instant - b[i].instant), Absolu(a[i].image - b[i].image),
						 Absolu(a[i].x - b[i].x), Absolu(a[i].y - b[i].y));
		}
		std::fclose(fichier);
		return 0;
	}

} 

int main() {
	const char *mode = std::getenv("XR_MODE");
	if (mode == nullptr) {
		mode = "sim";
	}
	if (std::strcmp(mode, "sim") == 0) {
		return Relever(false, "valeurs-sim.txt");
	}
	if (std::strcmp(mode, "casque") == 0) {
		return Relever(true, "valeurs-autre.txt");
	}
	if (std::strcmp(mode, "comparer") == 0) {
		return Comparer();
	}
	logger.Error("[test] XR_MODE inconnu : sim, casque ou comparer");
	return 1;
}