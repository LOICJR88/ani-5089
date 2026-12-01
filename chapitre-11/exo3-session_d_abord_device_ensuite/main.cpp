#include <iostream>
#include <string>

int main()
{
    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    bool session = false;
    bool exigences = false;
    bool device = false;
    bool complet = false;
    int fautes = 0;
    int repli = 0;

    for (int i = 0; i < n; ++i) {
        std::string geste;
        if (!(std::cin >> geste)) {
            break;
        }

        std::string verdict = "OK";
        if (geste == "SESSION") {
            if (session) {
                verdict = "DEJA CREEE";
            } else {
                session = true;
            }
        } else if (geste == "EXIGENCES") {
            if (!session) {
                verdict = "PAS DE SESSION";
            } else {
                exigences = true;
            }
        } else if (geste == "DEVICE") {
            if (device) {
                verdict = "DEJA CREE";
            } else if (!session) {
                verdict = "SANS SESSION";
            } else {
                device = true;
                complet = exigences;
                if (!complet) {
                    verdict = "EXIGENCES IGNOREES";
                }
            }
        } else if (geste == "LIER") {
            if (!device) {
                verdict = "PAS DE DEVICE";
            } else if (!complet) {
                verdict = "LIAISON ECHOUE";
                repli = 1;
            }
        }

        if (verdict != "OK") {
            ++fautes;
        }
        std::cout << i + 1 << ' ' << geste << ' ' << verdict << '\n';
    }

    std::cout << "FAUTES " << fautes << '\n';
    std::cout << "REPLI " << repli << '\n';
    return 0;
}