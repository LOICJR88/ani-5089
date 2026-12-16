#include <iostream>

int main() {
    long long maxi = 0;
    long long duree = 0;
    long long pas = 0;
    int n = 0;
    std::cin >> maxi >> duree >> pas >> n;

    long long pasIntensite = maxi * pas / duree;
    if (maxi != 0 && pasIntensite < 1) {
        pasIntensite = 1;
    }

    long long intensite = 0;
    int plein = 0;
    int pleines = 0;

    for (int i = 1; i <= n; ++i) {
        int bouge = 0;
        std::cin >> bouge;

        if (bouge == 1) {
            intensite += pasIntensite;
            if (intensite > maxi) {
                intensite = maxi;
            }
        } else {
            intensite -= pasIntensite;
            if (intensite < 0) {
                intensite = 0;
            }
        }

        std::cout << i << " " << intensite << "\n";

        if (intensite == maxi) {
            ++pleines;
            if (plein == 0) {
                plein = i;
            }
        }
    }

    std::cout << "PLEIN " << plein << "\n";
    std::cout << "PLEINES " << pleines << "\n";
    return 0;
}