#include <algorithm>
#include <cstddef>
#include <iostream>
#include <vector>

int main()
{
    long long budget = 0;
    int n = 0;

    if (!(std::cin >> budget >> n)) {
        n = 0;
    }

    std::vector<long long> durees;
    long long somme = 0;
    long long maximum = 0;
    int depassements = 0;
    int suite = 0;
    int pireSuite = 0;

    for (int i = 0; i < n; ++i) {
        long long duree = 0;
        if (!(std::cin >> duree)) {
            break;
        }

        durees.push_back(duree);
        somme += duree;
        maximum = std::max(maximum, duree);

        if (duree > budget) {
            ++depassements;
            ++suite;
            pireSuite = std::max(pireSuite, suite);
        } else {
            suite = 0;
        }
    }

    long long moyenne = 0;
    long long mediane = 0;

    if (!durees.empty()) {
        const std::size_t taille = durees.size();
        moyenne = somme / static_cast<long long>(taille);

        std::vector<long long> triees = durees;
        std::sort(triees.begin(), triees.end());

        if (taille % 2 == 1) {
            mediane = triees[taille / 2];
        } else {
            mediane = (triees[taille / 2 - 1] + triees[taille / 2]) / 2;
        }
    }

    std::cout << "MOYENNE " << moyenne << '\n';
    std::cout << "MEDIANE " << mediane << '\n';
    std::cout << "MAXIMUM " << maximum << '\n';
    std::cout << "DEPASSEMENTS " << depassements << '\n';
    std::cout << "PIRE SUITE " << pireSuite << '\n';

    return 0;
}