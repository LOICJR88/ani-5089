#include <iostream>

int main() {
    long long vitesse = 0;
    long long remplacement = 0;
    int n = 0;
    std::cin >> vitesse >> remplacement >> n;

    int bornes = 0;
    long long total = 0;

    for (int i = 0; i < n; ++i) {
        long long duree = 0;
        std::cin >> duree;

        const bool refuse = (duree < 0) || (duree > 250000);
        const long long pas = refuse ? remplacement : duree;
        const long long distance = vitesse * pas / 1000000;

        if (refuse) {
            ++bornes;
        }
        total += distance;

        std::cout << pas << " " << distance << " " << (refuse ? "BORNE" : "OK") << "\n";
    }

    std::cout << "BORNES " << bornes << "\n";
    std::cout << "TOTAL " << total << "\n";
    return 0;
}