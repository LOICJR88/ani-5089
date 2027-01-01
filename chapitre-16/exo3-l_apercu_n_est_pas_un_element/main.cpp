#include <iostream>

int main() {
    int n = 0;
    std::cin >> n;

    bool enCours = false;
    long long depart = 0;
    long long courantX = 0;
    int murs = 0;
    int apercus = 0;

    for (int i = 1; i <= n; ++i) {
        int courant = 0;
        int change = 0;
        long long x = 0;
        std::cin >> courant >> change >> x;

        std::cout << i << ' ';
        if (courant == 1 && change == 1) {
            depart = x;
            courantX = x;
            enCours = true;
            std::cout << "DEPART " << x << '\n';
        } else if (enCours && courant == 1) {
            courantX = x;
            ++apercus;
            std::cout << "APERCU " << depart << ' ' << courantX << '\n';
        } else if (enCours) {
            enCours = false;
            ++murs;
            std::cout << "MUR " << depart << ' ' << courantX << '\n';
        } else {
            std::cout << "RIEN" << '\n';
        }
    }

    std::cout << "MURS " << murs << '\n';
    std::cout << "APERCUS " << apercus << '\n';
    return 0;
}
