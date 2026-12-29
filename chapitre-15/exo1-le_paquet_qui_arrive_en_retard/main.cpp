#include <iostream>
#include <map>
#include <string>

int main()
{
    int nombrePaquets = 0;
    if (!(std::cin >> nombrePaquets))
    {
        return 0;
    }

    // Un dernier numero applique par expediteur. Absent = 0.
    std::map<std::string, long long> dernierApplique;
    int appliques = 0;
    int jetes = 0;

    for (int ordre = 1; ordre <= nombrePaquets; ++ordre)
    {
        std::string expediteur;
        long long numero = 0;
        if (!(std::cin >> expediteur >> numero))
        {
            break;
        }

        // operator[] cree l'expediteur inconnu avec la valeur 0.
        long long& dernier = dernierApplique[expediteur];

        std::cout << ordre << ' ' << expediteur << ' ' << numero << ' ';

        if (numero > dernier)
        {
            dernier = numero;
            ++appliques;
            std::cout << "APPLIQUE\n";
        }
        else
        {
            ++jetes;
            std::cout << "JETE\n";
        }
    }

    std::cout << "APPLIQUES " << appliques << '\n';
    std::cout << "JETES " << jetes << '\n';
    return 0;
}