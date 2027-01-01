#include <iostream>
#include <string>

std::string Symptome(const std::string& permission) {
    if (permission == "RESEAU") {
        return "PERSONNE NE VOUS VOIT";
    }
    if (permission == "STOCKAGE") {
        return "SAUVEGARDE MUETTE";
    }
    if (permission == "SUIVI_DES_MAINS") {
        return "MAINS IMMOBILES";
    }
    if (permission == "MICRO") {
        return "VOIX ABSENTE";
    }
    return "INCONNU";
}

int main() {
    int n = 0;
    std::cin >> n;

    int deTrop = 0;
    int oubliees = 0;

    for (int i = 0; i < n; ++i) {
        std::string permission;
        int demandee = 0;
        int employee = 0;
        std::cin >> permission >> demandee >> employee;

        std::string verdict;
        std::string symptome = "-";
        if (demandee == 1 && employee == 1) {
            verdict = "OK";
        } else if (demandee == 1) {
            verdict = "DE TROP";
            ++deTrop;
        } else if (employee == 1) {
            verdict = "OUBLIEE";
            symptome = Symptome(permission);
            ++oubliees;
        } else {
            verdict = "SANS OBJET";
        }

        std::cout << permission << ' ' << verdict << ' ' << symptome << '\n';
    }

    std::cout << "DE TROP " << deTrop << '\n';
    std::cout << "OUBLIEES " << oubliees << '\n';
    return 0;
}
