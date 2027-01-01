#include <iostream>
#include <string>
#include <vector>

struct Etat {
    long long position;
    int presence;
};

struct Commande {
    Etat avant;
    Etat apres;
};

int main() {
    int n = 0;
    std::cin >> n;

    Etat objet = {0, 0};
    std::vector<Commande> faites;
    std::vector<Commande> defaites;
    int refus = 0;

    for (int i = 1; i <= n; ++i) {
        std::string action;
        std::cin >> action;
        std::string raison;

        if (action == "POSER" || action == "DEPLACER") {
            long long x = 0;
            std::cin >> x;
            if (action == "DEPLACER" && objet.presence == 0) {
                raison = "ABSENT";
            } else {
                Commande c = {objet, {x, 1}};
                objet = c.apres;
                faites.push_back(c);
                defaites.clear();
            }
        } else if (action == "ANNULER") {
            if (faites.empty()) {
                raison = "RIEN AVANT";
            } else {
                Commande c = faites.back();
                faites.pop_back();
                objet = c.avant;
                defaites.push_back(c);
            }
        } else if (action == "REFAIRE") {
            if (defaites.empty()) {
                raison = "RIEN APRES";
            } else {
                Commande c = defaites.back();
                defaites.pop_back();
                objet = c.apres;
                faites.push_back(c);
            }
        }

        std::cout << i << ' ' << action << ' ';
        if (!raison.empty()) {
            ++refus;
            std::cout << "REFUSE " << raison << '\n';
        } else {
            std::cout << objet.position << ' ' << objet.presence << ' ' << faites.size() << '\n';
        }
    }

    std::cout << "REFUS " << refus << '\n';
    std::cout << "HISTORIQUE " << faites.size() << '\n';
    return 0;
}
