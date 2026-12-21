#include <iostream>
#include <string>

int main() {
    long long minimale = 0;  
    int n = 0;
    std::cin >> minimale >> n;

    int planchers = 0;
    int dangereux = 0;

    for (int i = 0; i < n; ++i) {
        std::string nom;
        long long distance = 0;
        std::cin >> nom >> distance;

        const long long retenue = distance > minimale ? distance : minimale;
        long long avec = 0;
        if (retenue != 0) {
            avec = minimale * 1000 / retenue;
        }

        std::string sans = "INFINI";
        bool danger = true;
        if (distance != 0) {
            const long long gain = minimale * 1000 / distance;
            sans = std::to_string(gain);
            danger = gain >= 10000;   
        }
        if (danger) {
            ++dangereux;
        }

        std::string verdict = "OK";
        if (distance < minimale) {    
            verdict = "PLANCHER";
            ++planchers;
        }

        std::cout << nom << ' ' << avec << ' ' << sans << ' '
                  << verdict << '\n';
    }

    std::cout << "PLANCHERS " << planchers << '\n';
    std::cout << "DANGEREUX " << dangereux << '\n';
    return 0;
}