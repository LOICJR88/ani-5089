#include <iostream>
#include <string>

int main() {
    int n = 0;
    std::cin >> n;

    int partiels = 0;
    int sauts = 0;

    for (int i = 0; i < n; ++i) {
        std::string nom;
        int centre = 0;
        int haut = 0;
        int cote = 0;
        long long volume = 0;
        std::cin >> nom >> centre >> haut >> cote >> volume;

        const int bloques = centre + haut + cote;
        const long long occlusion = bloques * 1000 / 3;
        const long long resultat = volume * (1000 - occlusion) / 1000;

        const long long unRayon = centre == 1 ? 1000 : 0;

        std::string verdict;
        if (bloques == 0) {
            verdict = "LIBRE";
        } else if (bloques == 3) {
            verdict = "OCCLUS";
        } else {
            verdict = "PARTIEL";
            ++partiels;
        }

        const long long ecart = occlusion > unRayon ? occlusion - unRayon
                                                    : unRayon - occlusion;
        if (ecart > 333) {   
            ++sauts;
        }

        std::cout << nom << ' ' << occlusion << ' ' << resultat << ' '
                  << unRayon << ' ' << verdict << '\n';
    }

    std::cout << "PARTIELS " << partiels << '\n';
    std::cout << "SAUTS " << sauts << '\n';
    return 0;
}