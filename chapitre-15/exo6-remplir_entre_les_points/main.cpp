#include <cstddef>
#include <iostream>
#include <vector>

int main()
{
    long long images = 0;
    int nombrePositions = 0;
    if (!(std::cin >> images >> nombrePositions))
    {
        return 0;
    }

    std::vector<long long> positions;
    for (int i = 0; i < nombrePositions; ++i)
    {
        long long position = 0;
        if (!(std::cin >> position))
        {
            break;
        }
        positions.push_back(position);
    }

    long long numero = 0;
    long long saut = 0;

    for (std::size_t s = 1; s < positions.size(); ++s)
    {
        const long long depart = positions[s - 1];
        const long long arrivee = positions[s];

        long long ecart = arrivee - depart;
        if (ecart < 0)
        {
            ecart = -ecart;
        }
        if (ecart > saut)
        {
            saut = ecart;
        }

        for (long long i = 0; i < images; ++i)
        {
            const long long fraction = i * 1000 / images;
            const long long position = depart + (arrivee - depart) * i / images;
            std::cout << numero << ' ' << fraction << ' ' << position << '\n';
            ++numero;
        }
    }

    if (!positions.empty())
    {
        std::cout << numero << " 1000 " << positions.back() << '\n';
        ++numero;
    }

    std::cout << "IMAGES " << numero << '\n';
    std::cout << "SAUT " << saut << '\n';
    return 0;
}