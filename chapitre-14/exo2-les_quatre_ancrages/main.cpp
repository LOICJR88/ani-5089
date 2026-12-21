#include <iostream>
#include <string>

static std::string Recommande(const std::string& nature) {
    if (nature == "LIEU") return "MONDE";
    if (nature == "EMPORTE") return "CORPS";
    if (nature == "CONSULTE") return "MAIN";
    if (nature == "ALERTE_BREVE") return "TETE";
    return "INCONNU";
}

int main() {
    int n = 0;
    std::cin >> n;

    int derobent = 0;
    int bienPlacees = 0;

    for (int i = 0; i < n; ++i) {
        std::string info;
        std::string nature;
        std::string ancrage;
        std::cin >> info >> nature >> ancrage;

        const std::string recommande = Recommande(nature);

        std::string verdict;
        if (recommande == "INCONNU") {

            verdict = "INCONNU";
        } else if (ancrage == recommande) {
            verdict = "OK";
            ++bienPlacees;
        } else if (ancrage == "TETE") {
            verdict = "SE DEROBE";
            ++derobent;
        } else {
            verdict = "MAUVAIS ANCRAGE";  
        }

        std::cout << info << ' ' << recommande << ' ' << verdict << '\n';
    }

    std::cout << "SE DEROBENT " << derobent << '\n';
    std::cout << "BIEN PLACEES " << bienPlacees << '\n';
    return 0;
}
