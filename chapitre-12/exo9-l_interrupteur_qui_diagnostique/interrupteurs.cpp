// interrupteurs.cpp
// Interrupteurs de diagnostic : chaque poste lourd se coupe par une variable
// d'environnement, SANS recompiler. Branchement reel : NKXRDemo/main.cpp.
//   NK_XR_SHADOW : ombres de la scene (defaut 1 = allume)
//   NK_XR_SSAO, NK_XR_BLOOM, NK_XR_TAA, NK_XR_FXAA : post-traitement.
//     Variable absente = reglage par defaut du moteur ; 0 = coupe ; 1 = allume.
// Dans la demo, pour le simulateur, le branchement ressemble a ceci :
//   if (getenv("NK_XR_SSAO") != nullptr) {
//       cfgEye.postProcess.ssao = (EnvU64("NK_XR_SSAO", 0) != 0);
//   }
// (meme motif pour NK_XR_BLOOM, NK_XR_TAA et NK_XR_FXAA).

#include <cstdio>
#include <cstdlib>

// Lit une variable entiere ; renvoie le defaut si elle est absente ou vide.
static unsigned long long EnvU64(const char *nom, unsigned long long defaut)
{
    const char *texte = std::getenv(nom);
    if (texte == nullptr || texte[0] == '\0') {
        return defaut;
    }
    return std::strtoull(texte, nullptr, 10);
}

// Etat d'un poste : variable absente, allume ou coupe.
static const char *Etat(const char *nom)
{
    const char *texte = std::getenv(nom);
    if (texte == nullptr || texte[0] == '\0') {
        return "DEFAUT MOTEUR";
    }
    if (std::strtoull(texte, nullptr, 10) != 0) {
        return "ALLUME";
    }
    return "ETEINT";
}

int main()
{
    const bool ombres = (EnvU64("NK_XR_SHADOW", 1) != 0);

    std::printf("ombres (NK_XR_SHADOW) : %s\n", ombres ? "ALLUME" : "ETEINT");
    std::printf("occultation ambiante SSAO (NK_XR_SSAO) : %s\n", Etat("NK_XR_SSAO"));
    std::printf("bloom (NK_XR_BLOOM) : %s\n", Etat("NK_XR_BLOOM"));
    std::printf("lissage temporel TAA (NK_XR_TAA) : %s\n", Etat("NK_XR_TAA"));
    std::printf("anticrenelage FXAA (NK_XR_FXAA) : %s\n", Etat("NK_XR_FXAA"));

    return 0;
}