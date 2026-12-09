#include <cstdio>
#include <cstdlib>

static unsigned long long EnvU64(const char *nom, unsigned long long defaut)
{
    const char *texte = std::getenv(nom);
    if (texte == nullptr || texte[0] == '\0') {
        return defaut;
    }
    return std::strtoull(texte, nullptr, 10);
}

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
