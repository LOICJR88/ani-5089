// Compilation : clang++ -std=c++17 -Wall decouverte.cpp -o decouverte.exe -lws2_32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#include <conio.h>

#include <chrono>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <thread>

const unsigned short PORT_BALISE = 7776;
const long long PERIODE_MS = 1000;
const long long PEREMPTION_MS = 3000;

struct Hote
{
    std::string nom;
    int port = 0;
    long long derniere = 0;
};

static long long maintenantMs()
{
    using namespace std::chrono;
    return duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();
}

static SOCKET ouvrir(unsigned short port, bool diffusion)
{
    SOCKET s = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (s == INVALID_SOCKET)
    {
        return INVALID_SOCKET;
    }

    if (diffusion)
    {
        BOOL oui = TRUE;
        setsockopt(s, SOL_SOCKET, SO_REUSEADDR, reinterpret_cast<const char*>(&oui), sizeof(oui));
        setsockopt(s, SOL_SOCKET, SO_BROADCAST, reinterpret_cast<const char*>(&oui), sizeof(oui));
    }

    sockaddr_in local = {};
    local.sin_family = AF_INET;
    local.sin_addr.s_addr = htonl(INADDR_ANY);
    local.sin_port = htons(port);

    u_long nonBloquant = 1;
    if (bind(s, reinterpret_cast<const sockaddr*>(&local), sizeof(local)) != 0 ||
        ioctlsocket(s, FIONBIO, &nonBloquant) != 0)
    {
        closesocket(s);
        return INVALID_SOCKET;
    }
    return s;
}

static void envoyer(SOCKET s, const sockaddr_in& cible, const std::string& message)
{
    sendto(s, message.c_str(), static_cast<int>(message.size()), 0,
           reinterpret_cast<const sockaddr*>(&cible), sizeof(cible));
}

int main(int argc, char** argv)
{
    if (argc < 2)
    {
        std::cout << "Usage : decouverte.exe nom [portDeJeu] [--sans-diffusion]\n";
        return 1;
    }

    const std::string monNom = argv[1];
    int monPort = 7777;
    if (argc >= 3)
    {
        std::istringstream lecture(argv[2]);
        lecture >> monPort;
    }
    const bool diffuser = !(argc >= 4 && std::string(argv[3]) == "--sans-diffusion");

    WSADATA donnees;
    if (WSAStartup(MAKEWORD(2, 2), &donnees) != 0)
    {
        std::cout << "Winsock indisponible\n";
        return 1;
    }

    SOCKET balises = ouvrir(PORT_BALISE, true);
    SOCKET jeu = ouvrir(static_cast<unsigned short>(monPort), false);
    if (balises == INVALID_SOCKET || jeu == INVALID_SOCKET)
    {
        std::cout << "Impossible d'ouvrir les ports " << PORT_BALISE << " et " << monPort << "\n";
        WSACleanup();
        return 1;
    }

    const std::string monId = std::to_string(GetCurrentProcessId()) + "-" + std::to_string(maintenantMs());
    const std::string suite = " " + monId + " " + monNom + " " + std::to_string(monPort);

    sockaddr_in diffusion = {};
    diffusion.sin_family = AF_INET;
    diffusion.sin_addr.s_addr = htonl(INADDR_BROADCAST);
    diffusion.sin_port = htons(PORT_BALISE);

    std::map<std::string, Hote> hotes;   
    std::set<std::string> manuels;       
    std::string saisie;
    bool enSaisie = false;
    bool continuer = true;
    long long prochaine = 0;

    std::cout << monNom << " : balises " << PORT_BALISE << ", jeu " << monPort
              << (diffuser ? "" : " (diffusion coupee)") << "\n"
              << "m : saisir une adresse, l : ecrire liste.txt, q : quitter\n";

    auto recevoir = [&](SOCKET s)
    {
        for (int i = 0; i < 64; ++i)
        {
            char tampon[256];
            sockaddr_in source = {};
            int taille = sizeof(source);
            const int n = recvfrom(s, tampon, sizeof(tampon) - 1, 0,
                                   reinterpret_cast<sockaddr*>(&source), &taille);
            if (n == SOCKET_ERROR)
            {
                if (WSAGetLastError() == WSAEWOULDBLOCK)
                {
                    break;
                }
                continue;
            }

            std::istringstream paquet(std::string(tampon, static_cast<std::size_t>(n)));
            std::string marque, type, id, nom;
            int port = 0;
            if (!(paquet >> marque >> type >> id >> nom >> port) || marque != "NKB1" || id == monId)
            {
                continue;
            }

            char ip[INET_ADDRSTRLEN] = {};
            inet_ntop(AF_INET, &source.sin_addr, ip, sizeof(ip));
            Hote& hote = hotes[std::string(ip) + ":" + std::to_string(port)];
            hote.nom = nom;
            hote.port = port;
            hote.derniere = maintenantMs();

            if (type == "DEMANDE")
            {
                envoyer(s, source, "NKB1 BALISE" + suite);
            }
        }
    };

    while (continuer)
    {
        recevoir(balises);
        recevoir(jeu);

        while (_kbhit())
        {
            const int c = _getch();
            if (c == 0 || c == 224)
            {
                _getch();
                continue;
            }

            if (enSaisie)
            {
                if (c == '\r')
                {
                    enSaisie = false;
                    std::cout << "\n";
                    const std::size_t deux = saisie.find(':');
                    const std::string ip = saisie.substr(0, deux);
                    int port = 7777;
                    if (deux != std::string::npos)
                    {
                        std::istringstream lecture(saisie.substr(deux + 1));
                        lecture >> port;
                    }
                    in_addr verification = {};
                    if (inet_pton(AF_INET, ip.c_str(), &verification) == 1 && port > 0 && port < 65536)
                    {
                        manuels.insert(ip + ":" + std::to_string(port));
                        std::cout << "Adresse ajoutee : " << ip << ":" << port << "\n";
                    }
                    else
                    {
                        std::cout << "Adresse invalide\n";
                    }
                }
                else if (c == '\b')
                {
                    if (!saisie.empty())
                    {
                        saisie.pop_back();
                        std::cout << "\b \b" << std::flush;
                    }
                }
                else
                {
                    saisie += static_cast<char>(c);
                    std::cout << static_cast<char>(c) << std::flush;
                }
            }
            else if (c == 'm')
            {
                enSaisie = true;
                saisie.clear();
                std::cout << "Adresse (IP:port de jeu) puis Entree : " << std::flush;
            }
            else if (c == 'l')
            {
                std::ofstream fichier("liste.txt");
                const long long t = maintenantMs();
                for (const auto& paire : hotes)
                {
                    const Hote& h = paire.second;
                    fichier << "hote : " << h.nom << ", port : " << h.port
                            << ", age : " << (t - h.derniere) << "\n";
                }
                std::cout << "liste.txt ecrit (" << hotes.size() << " hotes)\n";
            }
            else if (c == 'q')
            {
                continuer = false;
            }
        }

        const long long t = maintenantMs();

        for (auto it = hotes.begin(); it != hotes.end();)
        {
            if (t - it->second.derniere > PEREMPTION_MS)
            {
                std::cout << "\nParti : " << it->second.nom << " (" << it->first << ")\n";
                it = hotes.erase(it);
            }
            else
            {
                ++it;
            }
        }

        if (t >= prochaine)
        {
            prochaine = t + PERIODE_MS;
            if (diffuser)
            {
                envoyer(balises, diffusion, "NKB1 BALISE" + suite);
            }
            for (const std::string& adresse : manuels)
            {
                const std::size_t deux = adresse.find(':');
                sockaddr_in cible = {};
                cible.sin_family = AF_INET;
                inet_pton(AF_INET, adresse.substr(0, deux).c_str(), &cible.sin_addr);
                int port = 0;
                std::istringstream lecture(adresse.substr(deux + 1));
                lecture >> port;
                cible.sin_port = htons(static_cast<unsigned short>(port));
                envoyer(jeu, cible, "NKB1 DEMANDE" + suite);
            }

            if (!enSaisie)
            {
                std::cout << "--- " << hotes.size() << " hote(s) ---\n";
                for (const auto& paire : hotes)
                {
                    const Hote& h = paire.second;
                    std::cout << "hote : " << h.nom << ", port : " << h.port
                              << ", age : " << (t - h.derniere) << "\n";
                }
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }

    closesocket(balises);
    closesocket(jeu);
    WSACleanup();
    return 0;
}