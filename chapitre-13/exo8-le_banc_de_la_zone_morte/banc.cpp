#include <iomanip>
#include <iostream>

#include "manche.h"

int main() {
    const float zone = 0.15f;
    const float vitesseMax = 2.5f;
    const float valeurs[] = {0.0f, 0.08f, 0.15f, 0.30f, 0.60f, 1.00f};

    std::cout << std::fixed << std::setprecision(3);
    for (const float manche : valeurs) {
        std::cout << manche << " "
                  << VitesseSeuillee(manche, zone, vitesseMax) << " "
                  << VitesseRetiree(manche, zone, vitesseMax) << "\n";
    }
    return 0;
}