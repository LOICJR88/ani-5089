#include <iostream>
#include <string>

int main()
{
    int nombre = 0;
    if (!(std::cin >> nombre))
    {
        return 0;
    }

    int fautes = 0;
    int correctes = 0;

    for (int i = 0; i < nombre; ++i)
    {
        std::string donnee;
        std::string canal;
        if (!(std::cin >> donnee >> canal))
        {
            break;
        }

        const bool etat = donnee == "POSE_TETE" || donnee == "POSE_MAINS";
        const bool evenement = donnee == "OBJET_PRIS" || donnee == "MUR_POSE" || donnee == "ARRIVEE";

        std::cout << donnee << ' ';

        if (!etat && !evenement)
        {
            std::cout << "INCONNUE INCONNU\n";
            continue;
        }

        std::cout << (etat ? "ETAT " : "EVENEMENT ");

        if (etat && canal == "FIABLE")
        {
            ++fautes;
            std::cout << "TROP CHER\n";
        }
        else if (evenement && canal == "NON_FIABLE")
        {
            ++fautes;
            std::cout << "PERDU UN JOUR\n";
        }
        else
        {
            ++correctes;
            std::cout << "OK\n";
        }
    }

    std::cout << "FAUTES " << fautes << '\n';
    std::cout << "CORRECTES " << correctes << '\n';
    return 0;
}