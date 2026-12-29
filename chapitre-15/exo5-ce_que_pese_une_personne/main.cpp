#include <iostream>
#include <string>

int main()
{
    long long octetsPose = 0;
    long long posesParPersonne = 0;
    long long entete = 0;
    int nombreCas = 0;
    if (!(std::cin >> octetsPose >> posesParPersonne >> entete >> nombreCas))
    {
        return 0;
    }

    const long long poids = octetsPose * posesParPersonne + entete;

    long long maximum = 0;
    long long minimum = 0;
    bool premier = true;

    for (int i = 0; i < nombreCas; ++i)
    {
        std::string nom;
        long long personnes = 0;
        long long cadence = 0;
        if (!(std::cin >> nom >> personnes >> cadence))
        {
            break;
        }

        const long long debit = poids * personnes * cadence;
        const long long centiemes = debit * 100 / 1024;

        std::cout << nom << ' ' << poids << ' ' << debit << ' ' << centiemes << '\n';

        if (premier || debit > maximum)
        {
            maximum = debit;
        }
        if (premier || debit < minimum)
        {
            minimum = debit;
        }
        premier = false;
    }

    const long long rapport = minimum != 0 ? maximum * 100 / minimum : 0;

    std::cout << "MAXIMUM " << maximum << '\n';
    std::cout << "RAPPORT " << rapport << '\n';
    return 0;
}