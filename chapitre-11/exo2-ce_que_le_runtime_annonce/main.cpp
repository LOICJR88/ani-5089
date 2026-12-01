#include <iostream>
#include <set>
#include <string>

int main()
{
    int e = 0;
    if (!(std::cin >> e)) {
        return 0;
    }

    std::set<std::string> offertes;
    for (int i = 0; i < e && std::cin; ++i) {
        std::string extension;
        std::cin >> extension;
        offertes.insert(extension);
    }

    int f = 0;
    std::cin >> f;

    int renoncees = 0;
    for (int i = 0; i < f; ++i) {
        std::string fonction;
        std::string extension;
        if (!(std::cin >> fonction >> extension)) {
            break;
        }

        if (offertes.count(extension) > 0) {
            std::cout << fonction << " DISPONIBLE\n";
        } else {
            std::cout << fonction << " RENONCEE\n";
            ++renoncees;
        }
    }

    std::cout << "OFFERTES " << e << '\n';
    std::cout << "RENONCEES " << renoncees << '\n';
    return 0;

}