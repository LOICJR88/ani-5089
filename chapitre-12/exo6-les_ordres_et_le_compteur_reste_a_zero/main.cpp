#include <algorithm>
#include <iostream>
#include <string>

int main()
{
    int n = 0;
    if (!(std::cin >> n)) {
        n = 0;
    }

    long long economises = 0;
    int suspectes = 0;

    for (int i = 0; i < n; ++i) {
        std::string nom;
        long long objets = 0;
        long long groupes = 0;
        long long elimines = 0;

        if (!(std::cin >> nom >> objets >> groupes >> elimines)) {
            break;
        }

        const long long restants = std::max(objets - elimines, 0LL);

        const long long sans = restants * 2;
        const long long avec = std::min(groupes, restants) * 2;

        const bool suspecte = (elimines == 0);

        std::cout << nom << ' ' << restants << ' ' << sans << ' ' << avec << ' '
                  << (suspecte ? "AABB ABSENTES" : "OK") << '\n';

        economises += sans - avec;
        if (suspecte) {
            ++suspectes;
        }
    }

    std::cout << "ECONOMISES " << economises << '\n';
    std::cout << "SUSPECTES " << suspectes << '\n';

    return 0;
}