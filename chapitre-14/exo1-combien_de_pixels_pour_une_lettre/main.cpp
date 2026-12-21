#include <iostream>
#include <string>

int main() {
    long long densite = 0;
    int n = 0;
    std::cin >> densite >> n;

    int lisibles = 0;
    int illisibles = 0;

    for (int i = 0; i < n; ++i) {
        std::string nom;
        long long hauteur = 0;
        long long distance = 0;
        std::cin >> nom >> hauteur >> distance;

        long long angle = 0;
        long long pixels = 0;
        long long minimum = 0;
        if (distance != 0) {
            angle = hauteur * 5700 / distance;  
            pixels = densite * angle / 100;      
            minimum = distance / 57;             
        }

        std::string verdict;
        if (pixels < 10) {
            verdict = "ILLISIBLE";
            ++illisibles;
        } else if (pixels < 20) {
            verdict = "PENIBLE";                 
        } else {
            verdict = "LISIBLE";
            ++lisibles;
        }

        std::cout << nom << ' ' << angle << ' ' << pixels << ' '
                  << minimum << ' ' << verdict << '\n';
    }

    std::cout << "LISIBLES " << lisibles << '\n';
    std::cout << "ILLISIBLES " << illisibles << '\n';
    return 0;
}
