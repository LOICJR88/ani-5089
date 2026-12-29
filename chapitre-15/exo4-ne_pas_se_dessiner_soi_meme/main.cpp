#include <iostream>
#include <set>
#include <string>

int main()
{
    std::string moi;
    int nombrePaquets = 0;
    if (!(std::cin >> moi >> nombrePaquets))
    {
        return 0;
    }

    std::set<std::string> participants;
    int mesPaquets = 0;

    for (int i = 0; i < nombrePaquets; ++i)
    {
        std::string expediteur;
        if (!(std::cin >> expediteur))
        {
            break;
        }

        std::cout << expediteur << ' ';

        if (expediteur == moi)
        {
            ++mesPaquets;
            std::cout << "MOI\n";
        }
        else if (participants.insert(expediteur).second)
        {
            std::cout << "DESSINE\n";
        }
        else
        {
            std::cout << "DEJA VU\n";
        }
    }

    std::cout << "PARTICIPANTS " << participants.size() << '\n';
    std::cout << "CUBES " << participants.size() * 3 << '\n';
    std::cout << "MES PAQUETS " << mesPaquets << '\n';
    return 0;
}