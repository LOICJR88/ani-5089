#include <iostream>
#include <string>

int main() {
    long long facteur = 0;
    int n = 0;
    std::cin >> facteur >> n;

    int sains = 0;
    long long total = 0;

    for (int i = 0; i < n; ++i) {
        std::string nom;
        std::string config;
        long long exe = 0;
        long long origines = 0;
        long long employees = 0;
        int livreOrigines = 0;
        long long autres = 0;
        std::cin >> nom >> exe >> config >> origines >> employees >> livreOrigines >> autres;

        long long exeLivre = config == "Debug" ? exe * facteur / 100 : exe;
        long long textures = livreOrigines == 1 ? origines : employees;
        long long livree = exeLivre + textures + autres;
        long long devrait = exe + employees + autres;
        long long rapport = devrait == 0 ? 0 : livree * 100 / devrait;

        std::cout << nom << ' ' << livree << ' ' << devrait << ' ' << rapport << ' ';
        if (rapport <= 120) {
            ++sains;
            std::cout << "SAIN" << '\n';
        } else if (rapport <= 500) {
            std::cout << "GROS" << '\n';
        } else {
            std::cout << "DIX FOIS" << '\n';
        }

        total += livree;
    }

    std::cout << "SAINS " << sains << '\n';
    std::cout << "TOTAL " << total << '\n';
    return 0;
}
