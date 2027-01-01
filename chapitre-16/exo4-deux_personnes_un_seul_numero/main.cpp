#include <iostream>
#include <set>

int main() {
    long long base = 0;
    int n = 0;
    std::cin >> base >> n;

    std::set<long long> prefixes;
    std::set<long long> locaux;
    int collisions = 0;
    int doublons = 0;

    for (int i = 0; i < n; ++i) {
        long long participant = 0;
        long long local = 0;
        std::cin >> participant >> local;
        long long id = participant * base + local;

        std::cout << participant << ' ' << local << ' ' << local << ' ' << id << ' ';
        if (prefixes.count(id) > 0) {
            ++doublons;
            std::cout << "DOUBLON" << '\n';
        } else if (locaux.count(local) > 0) {
            ++collisions;
            std::cout << "COLLISION EVITEE" << '\n';
        } else {
            std::cout << "OK" << '\n';
        }

        prefixes.insert(id);
        locaux.insert(local);
    }

    std::cout << "COLLISIONS EVITEES " << collisions << '\n';
    std::cout << "DOUBLONS " << doublons << '\n';
    return 0;
}
