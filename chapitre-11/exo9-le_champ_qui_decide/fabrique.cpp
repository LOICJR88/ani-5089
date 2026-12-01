#include "NKLogger/NkLog.h"
#include "NKXR/NKXR.h"

using namespace nkentseu;
namespace nkxr = nkentseu::xr;

nkxr::NkXrSession *OuvrirSession(nkxr::NkXrSessionDesc &desc) {
	const bool casqueDemande = (desc.backend == nkxr::NkXrBackendType::NK_XR_BACKEND_OPENXR);
	logger.Info(casqueDemande ? "[fabrique] backend demande : CASQUE"
							  : "[fabrique] backend demande : SIMULATEUR");

	nkxr::NkXrSession *session = nkxr::NkXrSession::Create(desc);
	if (session == nullptr && casqueDemande) {
		logger.Warn("[fabrique] casque indisponible : repli sur le SIMULATEUR");
		desc.backend = nkxr::NkXrBackendType::NK_XR_BACKEND_SIMULATOR;
		session = nkxr::NkXrSession::Create(desc);
	}
	return session;
}