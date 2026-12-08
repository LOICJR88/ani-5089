#include <iostream>
#include <string>

int main()
{
    int n = 0;
    if (!(std::cin >> n)) {
        n = 0;
    }

    long long mono = 0;
    long long stereo = 0;

    for (int i = 0; i < n; ++i) {
        std::string poste;
        long long temps = 0;
        int depend = 0;

        if (!(std::cin >> poste >> temps >> depend)) {
            break;
        }

        const long long bienEcrit = (depend == 1) ? 2 * temps : temps;

        std::cout << poste << ' ' << bienEcrit << '\n';

        mono += temps;
        stereo += bienEcrit;
    }

    const long long fautif = 2 * mono;
    const long long gaspille = fautif - stereo;

    std::cout << "MONO " << mono << '\n';
    std::cout << "STEREO " << stereo << '\n';
    std::cout << "FAUTIF " << fautif << '\n';
    std::cout << "GASPILLE " << gaspille << '\n';

    return 0;
}