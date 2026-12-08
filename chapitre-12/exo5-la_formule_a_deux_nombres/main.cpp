#include <iostream>
#include <string>

static long long Pixels(long long largeur, long long hauteur, long long echelle)
{
    return (largeur * echelle / 1000) * (hauteur * echelle / 1000);
}

static long long Temps(long long fixe, long long pente, long long pixels)
{
    return fixe + pente * pixels / 1000000;
}

int main()
{
    long long fixe = 0;
    long long pente = 0;
    long long budget = 0;
    int n = 0;

    if (!(std::cin >> fixe >> pente >> budget >> n)) {
        n = 0;
    }

    int tiennent = 0;

    for (int i = 0; i < n; ++i) {
        std::string nom;
        long long largeur = 0;
        long long hauteur = 0;
        long long echelle = 0;

        if (!(std::cin >> nom >> largeur >> hauteur >> echelle)) {
            break;
        }

        const long long pixels = Pixels(largeur, hauteur, echelle);
        const long long temps = Temps(fixe, pente, pixels);
        const bool tient = temps <= budget;

        if (tient) {
            ++tiennent;
        }

        int meilleure = 0;
        for (int essai = 2000; essai >= 200; essai -= 5) {
            if (Temps(fixe, pente, Pixels(largeur, hauteur, essai)) <= budget) {
                meilleure = essai;
                break;
            }
        }

        std::cout << nom << ' ' << pixels << ' ' << temps << ' '
                  << (tient ? "TIENT" : "DEPASSE") << ' ';

        if (meilleure == 0) {
            std::cout << "AUCUNE" << '\n';
        } else {
            std::cout << meilleure << '\n';
        }
    }

    std::cout << "TIENNENT " << tiennent << '\n';

    return 0;
}