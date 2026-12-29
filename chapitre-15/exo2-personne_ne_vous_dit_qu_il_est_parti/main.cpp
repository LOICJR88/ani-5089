#include <iostream>
#include <string>
#include <vector>

struct Hote
{
    std::string nom;
    bool vu = false;
    long long dernier = 0;
};

int main()
{
    long long peremption = 0;
    int nombreHotes = 0;
    if (!(std::cin >> peremption >> nombreHotes))
    {
        return 0;
    }

    std::vector<Hote> hotes;
    for (int i = 0; i < nombreHotes; ++i)
    {
        Hote hote;
        std::cin >> hote.nom;
        hotes.push_back(hote);
    }

    int nombreBalises = 0;
    std::cin >> nombreBalises;
    for (int i = 0; i < nombreBalises; ++i)
    {
        long long instant = 0;
        std::string nom;
        std::cin >> instant >> nom;

        for (Hote& hote : hotes)
        {
            if (hote.nom == nom)
            {
                if (!hote.vu || instant > hote.dernier)
                {
                    hote.dernier = instant;
                    hote.vu = true;
                }
            }
        }
    }

    long long maintenant = 0;
    std::cin >> maintenant;

    int visibles = 0;
    int perdus = 0;
    for (const Hote& hote : hotes)
    {
        if (!hote.vu)
        {
            std::cout << hote.nom << " JAMAIS VU\n";
            continue;
        }

        const long long age = maintenant - hote.dernier;
        std::cout << hote.nom << ' ' << hote.dernier << ' ' << age << ' ';

        if (age <= peremption)
        {
            ++visibles;
            std::cout << "VISIBLE\n";
        }
        else
        {
            ++perdus;
            std::cout << "PERDU\n";
        }
    }

    std::cout << "VISIBLES " << visibles << '\n';
    std::cout << "PERDUS " << perdus << '\n';
    return 0;
}