#include <iostream>
#include <string>

int main() {
    long long facteur = 0;
    long long reference = 0;
    int n = 0;
    std::cin >> facteur >> reference >> n;

    const long long angleMinimal = facteur * reference;
    int tropPetites = 0;

    for (int i = 0; i < n; ++i) {
        std::string nom;
        long long largeur = 0;   
        long long distance = 0;  
        std::cin >> nom >> largeur >> distance;

        long long angle = 0;
        if (distance != 0) {
            angle = largeur * 5700 / distance;   
        }

        const long long largeurMinimale = angleMinimal * distance / 5700;

        std::string verdict;
        if (angle >= angleMinimal) {         
            verdict = "ASSEZ GRANDE";
        } else {
            verdict = "TROP PETITE";
            ++tropPetites;
        }

        std::cout << nom << ' ' << angle << ' ' << largeurMinimale << ' '
                  << verdict << '\n';
    }

    std::cout << "TROP PETITES " << tropPetites << '\n';
    std::cout << "MINIMUM ANGLE " << angleMinimal << '\n';
    return 0;
}