#include <iostream>
#include <string>

// Les quatre reglages du chapitre 17, proposes AVANT la premiere experience.
// Les valeurs par defaut sont les valeurs prudentes : on concoit pour la
// personne la plus sensible.

enum class Deplacement { Teleportation, Continu, LesDeux };
enum class Rotation { Crans, Continue, LesDeux };
enum class Vignettage { Aucun, Modere, Fort };

struct Reglages {
    Deplacement deplacement = Deplacement::Teleportation;
    Rotation rotation = Rotation::Crans;
    int angleCransDegres = 30;
    Vignettage vignettage = Vignettage::Modere;
};

// Pose une question a choix numerotes. Entree vide, texte invalide ou fin de
// saisie : on renvoie le defaut (jamais de blocage devant le reglage).
static int Demander(const std::string& question, const std::string& options,
                    int nombreChoix, int defaut) {
    std::cout << question << "\n" << options
              << "Votre choix [" << defaut << "] : ";
    std::string ligne;
    std::getline(std::cin, ligne);
    if (ligne.size() == 1 && ligne[0] >= '1' && ligne[0] <= '0' + nombreChoix) {
        return ligne[0] - '0';
    }
    return defaut;
}

static Reglages ProposerAvantLaPremiereExperience() {
    Reglages r;

    const int d = Demander(
        "1) Deplacement",
        "  1. Teleportation (recommande)\n  2. Continu\n  3. Les deux\n", 3, 1);
    r.deplacement = (d == 2) ? Deplacement::Continu
                  : (d == 3) ? Deplacement::LesDeux
                             : Deplacement::Teleportation;

    const int rot = Demander(
        "2) Rotation",
        "  1. Par crans (recommande)\n  2. Continue\n  3. Les deux\n", 3, 1);
    r.rotation = (rot == 2) ? Rotation::Continue
               : (rot == 3) ? Rotation::LesDeux
                            : Rotation::Crans;

    const int a = Demander(
        "3) Angle des crans",
        "  1. 15 degres\n  2. 30 degres (recommande)\n  3. 45 degres\n", 3, 2);
    r.angleCransDegres = (a == 1) ? 15 : (a == 3) ? 45 : 30;

    const int v = Demander(
        "4) Vignettage au mouvement",
        "  1. Aucun\n  2. Modere (recommande)\n  3. Fort\n", 3, 2);
    r.vignettage = (v == 1) ? Vignettage::Aucun
                 : (v == 3) ? Vignettage::Fort
                            : Vignettage::Modere;

    return r;
}

static const char* NomDeplacement(Deplacement d) {
    switch (d) {
        case Deplacement::Continu: return "continu";
        case Deplacement::LesDeux: return "teleportation et continu";
        default: return "teleportation";
    }
}

static const char* NomRotation(Rotation r) {
    switch (r) {
        case Rotation::Continue: return "continue";
        case Rotation::LesDeux: return "crans et continue";
        default: return "crans";
    }
}

static const char* NomVignettage(Vignettage v) {
    switch (v) {
        case Vignettage::Aucun: return "aucun";
        case Vignettage::Fort: return "fort";
        default: return "modere";
    }
}

int main() {
    // Les reglages passent AVANT la premiere experience, pas apres.
    const Reglages r = ProposerAvantLaPremiereExperience();

    // Ligne a recopier dans la fiche, sur la ligne "Reglages choisis :".
    std::cout << "\nReglages choisis : deplacement " << NomDeplacement(r.deplacement)
              << ", rotation " << NomRotation(r.rotation)
              << ", crans de " << r.angleCransDegres << " degres"
              << ", vignettage " << NomVignettage(r.vignettage) << "\n";

    // C'est ici, et seulement ici, que l'experience commencerait.
    return 0;
}