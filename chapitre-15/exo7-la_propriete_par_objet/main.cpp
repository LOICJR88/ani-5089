#include <iostream>
#include <map>
#include <string>

int main()
{
    std::string hote;
    int nombreActions = 0;
    if (!(std::cin >> hote >> nombreActions))
    {
        return 0;
    }

    std::map<std::string, std::string> proprietaires;
    int refus = 0;

    for (int numero = 1; numero <= nombreActions; ++numero)
    {
        std::string acteur;
        std::string action;
        std::string objet;
        if (!(std::cin >> acteur >> action >> objet))
        {
            break;
        }

        std::string& proprietaire = proprietaires.emplace(objet, hote).first->second;

        std::cout << numero << ' ' << acteur << ' ' << action << ' ' << objet << ' ';

        if (action == "SAISIR")
        {
            if (proprietaire == hote && acteur != hote)
            {
                proprietaire = acteur;
                std::cout << "ACCORDE\n";
            }
            else if (proprietaire == acteur)
            {
                ++refus;
                std::cout << "DEJA A VOUS\n";
            }
            else
            {
                ++refus;
                std::cout << "TENU PAR " << proprietaire << '\n';
            }
        }
        else
        {
            if (proprietaire == acteur)
            {
                proprietaire = hote;
                std::cout << "RENDU\n";
            }
            else
            {
                ++refus;
                std::cout << "PAS A VOUS\n";
            }
        }
    }

    int libres = 0;
    for (const auto& paire : proprietaires)
    {
        if (paire.second == hote)
        {
            ++libres;
        }
    }

    std::cout << "REFUS " << refus << '\n';
    std::cout << "LIBRES " << libres << '\n';
    return 0;
}