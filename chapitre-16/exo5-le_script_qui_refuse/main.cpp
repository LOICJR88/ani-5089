#include <iostream>
#include <string>

int main() {
    int n = 0;
    std::cin >> n;

    int arrets = 0;
    int passes = 0;

    for (int i = 0; i < n; ++i) {
        std::string nom;
        std::string config;
        int cleDonnee = 0;
        int cleDansDepot = 0;
        int journal = 0;
        int appareils = 0;
        std::cin >> nom >> config >> cleDonnee >> cleDansDepot >> journal >> appareils;

        std::string arret;
        if (config != "Release") {
            arret = "CONFIGURATION";
        } else if (cleDonnee == 0) {
            arret = "SANS CLE";
        } else if (cleDansDepot == 1) {
            arret = "CLE DANS LE DEPOT";
        } else if (appareils == 0) {
            arret = "AUCUN APPAREIL";
        } else if (appareils > 1) {
            arret = "PLUSIEURS APPAREILS";
        }

        std::cout << nom << ' ';
        if (!arret.empty()) {
            ++arrets;
            std::cout << "ARRET " << arret << '\n';
        } else {
            ++passes;
            std::cout << (journal == 0 ? "PASSE AVEC RAPPEL" : "PASSE") << '\n';
        }
    }

    std::cout << "ARRETS " << arrets << '\n';
    std::cout << "PASSES " << passes << '\n';
    return 0;
}
