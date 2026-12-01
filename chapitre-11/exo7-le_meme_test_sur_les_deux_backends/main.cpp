#include <iostream>
#include <string>

int main()
{
    long long tolerance = 0;
    int n = 0;
    if (!(std::cin >> tolerance >> n)) {
        return 0;
    }

    int divergents = 0;

    for (int i = 0; i < n; ++i) {
        std::string nom;
        long long sim = 0;
        long long casque = 0;
        if (!(std::cin >> nom >> sim >> casque)) {
            break;
        }

        long long ecart = sim - casque;
        if (ecart < 0) {
            ecart = -ecart;
        }

        std::string verdict = "DIVERGE";
        if (ecart == 0) {
            verdict = "IDENTIQUE";
        } else if (ecart <= tolerance) {
            verdict = "TOLERE";
        } else {
            ++divergents;
        }

        std::cout << nom << ' ' << ecart << ' ' << verdict << '\n';
    }

    int prouve = 0;
    if (n > 0 && divergents == 0) {
        prouve = 1;
    }

    std::cout << "DIVERGENTS " << divergents << '\n';
    std::cout << "PROUVE " << prouve << '\n';
    return 0;
}