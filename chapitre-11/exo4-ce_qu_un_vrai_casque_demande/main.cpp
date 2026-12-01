#include <iostream>
#include <string>

int main()
{
    long long echelle = 0;
    long long budget = 0;
    int n = 0;
    if (!(std::cin >> echelle >> budget >> n)) {
        return 0;
    }

    int tiennent = 0;
    long long economises = 0;

    for (int i = 0; i < n; ++i) {
        std::string nom;
        long long largeur = 0;
        long long hauteur = 0;
        if (!(std::cin >> nom >> largeur >> hauteur)) {
            break;
        }

        const long long largeurRendue = largeur * echelle / 1000;
        const long long hauteurRendue = hauteur * echelle / 1000;
        const long long total = largeurRendue * hauteurRendue * 2;
        const long long plein = largeur * hauteur * 2;
        economises += plein - total;

        std::string verdict = "DEPASSE";
        if (total <= budget) {
            verdict = "TIENT";
            ++tiennent;
        }

        std::cout << nom << ' ' << largeurRendue << ' ' << hauteurRendue
                  << ' ' << total << ' ' << verdict << '\n';
    }

    std::cout << "TIENNENT " << tiennent << '\n';
    std::cout << "ECONOMISES " << economises << '\n';
    return 0;
}