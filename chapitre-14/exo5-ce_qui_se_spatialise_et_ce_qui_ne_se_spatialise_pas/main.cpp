#include <iostream>
#include <string>

int main() {
    long long salle = 0;  
    int n = 0;
    std::cin >> salle >> n;

    int fautes = 0;
    int correctes = 0;

    for (int i = 0; i < n; ++i) {
        std::string son;
        int spatialise = 0;
        long long portee = 0;
        std::cin >> son >> spatialise >> portee;

        const bool dansLeMonde = son == "PORTE_QUI_GRINCE" ||
                                 son == "PAS_DANS_LE_COULOIR" ||
                                 son == "PLUIE";
        const bool sansSource = son == "MUSIQUE_AMBIANCE" ||
                                son == "CLIC_INTERFACE" ||
                                son == "VOIX_NARRATION";

        std::string verdict;
        if (!dansLeMonde && !sansSource) {
            verdict = "INCONNU";
        } else if (dansLeMonde && spatialise == 0) {
            verdict = "A SPATIALISER";
        } else if (sansSource && spatialise == 1) {
            verdict = "SPATIALISE A TORT";
        } else if (spatialise == 1 && portee > 5 * salle) {
            verdict = "PORTEE TROP GRANDE";
        } else {
            verdict = "OK";
        }

        if (verdict == "OK") {
            ++correctes;
        } else if (verdict != "INCONNU") {
            ++fautes;
        }

        std::cout << son << ' ' << verdict << '\n';
    }

    std::cout << "FAUTES " << fautes << '\n';
    std::cout << "CORRECTES " << correctes << '\n';
    return 0;
}