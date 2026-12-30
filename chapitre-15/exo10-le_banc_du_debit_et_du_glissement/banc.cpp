#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <winsock2.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iostream>
#include <string>
#include <thread>
#include <vector>

const int LARGEUR = 640;
const int HAUTEUR = 480;
const int INTERVALLE_MS = 50;       
const int IMAGES_PAR_PAQUET = 4;   
const int BORNE_MS = 100;         

struct V3 { float x, y, z; };
static V3 operator+(V3 a, V3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
static V3 operator-(V3 a, V3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
static V3 operator*(V3 a, float s) { return {a.x * s, a.y * s, a.z * s}; }
static V3 croix(V3 a, V3 b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }

struct Quat { float x, y, z, w; };
static V3 tourner(Quat q, V3 v)
{
    const V3 u = {q.x, q.y, q.z};
    const V3 t = croix(u, v) * 2.0f;
    return v + t * q.w + croix(u, t);
}

struct Pose { V3 position; Quat orientation; };

static std::vector<std::uint32_t> pixels(LARGEUR * HAUTEUR);
static std::vector<float> profondeur(LARGEUR * HAUTEUR);
static Pose camera;

static std::uint32_t couleur(int r, int g, int b)
{
    return static_cast<std::uint32_t>((r << 16) | (g << 8) | b);
}

static void triangle(V3 a, V3 b, V3 c, std::uint32_t teinte)
{
    const float aire = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
    if (std::fabs(aire) < 1e-6f) return;
    const int x0 = static_cast<int>(std::max(0.0f, std::floor(std::min({a.x, b.x, c.x}))));
    const int x1 = static_cast<int>(std::min(LARGEUR - 1.0f, std::ceil(std::max({a.x, b.x, c.x}))));
    const int y0 = static_cast<int>(std::max(0.0f, std::floor(std::min({a.y, b.y, c.y}))));
    const int y1 = static_cast<int>(std::min(HAUTEUR - 1.0f, std::ceil(std::max({a.y, b.y, c.y}))));
    for (int y = y0; y <= y1; ++y)
    {
        for (int x = x0; x <= x1; ++x)
        {
            const float px = x + 0.5f, py = y + 0.5f;
            const float wa = ((b.x - px) * (c.y - py) - (b.y - py) * (c.x - px)) / aire;
            const float wb = ((c.x - px) * (a.y - py) - (c.y - py) * (a.x - px)) / aire;
            const float wc = 1.0f - wa - wb;
            if (wa < -0.0001f || wb < -0.0001f || wc < -0.0001f) continue;
            const float inverse = wa * a.z + wb * b.z + wc * c.z;
            const int i = y * LARGEUR + x;
            if (inverse > profondeur[i])
            {
                profondeur[i] = inverse;
                pixels[i] = teinte;
            }
        }
    }
}

static void quadrilatere(const V3 monde[4], std::uint32_t teinte)
{
    const Quat inverse = {-camera.orientation.x, -camera.orientation.y, -camera.orientation.z, camera.orientation.w};
    V3 vue[4];
    for (int i = 0; i < 4; ++i) vue[i] = tourner(inverse, monde[i] - camera.position);

    const float proche = -0.05f;
    V3 sortie[8];
    int n = 0;
    for (int i = 0; i < 4; ++i)
    {
        const V3 p = vue[i], q = vue[(i + 1) % 4];
        const bool dp = p.z <= proche, dq = q.z <= proche;
        if (dp) sortie[n++] = p;
        if (dp != dq) sortie[n++] = p + (q - p) * ((proche - p.z) / (q.z - p.z));
    }
    if (n < 3) return;

    const float focale = (LARGEUR / 2) / std::tan(35.0f * 3.14159265f / 180.0f);
    for (int i = 0; i < n; ++i)
    {
        const float d = -sortie[i].z;
        sortie[i] = {LARGEUR / 2 + focale * sortie[i].x / d, HAUTEUR / 2 - focale * sortie[i].y / d, 1.0f / d};
    }
    for (int i = 1; i + 1 < n; ++i) triangle(sortie[0], sortie[i], sortie[i + 1], teinte);
}

static void boite(const Pose& pose, V3 decalage, V3 demi, int r, int g, int b)
{
    V3 s[8];
    for (int i = 0; i < 8; ++i)
    {
        const V3 local = {decalage.x + ((i & 1) ? demi.x : -demi.x),
                          decalage.y + ((i & 2) ? demi.y : -demi.y),
                          decalage.z + ((i & 4) ? demi.z : -demi.z)};
        s[i] = tourner(pose.orientation, local) + pose.position;
    }
    static const int faces[6][4] = {{0, 1, 3, 2}, {4, 6, 7, 5}, {0, 4, 5, 1}, {2, 3, 7, 6}, {0, 2, 6, 4}, {1, 5, 7, 3}};
    static const float eclairage[6] = {0.90f, 0.60f, 0.45f, 1.00f, 0.72f, 0.80f};
    for (int f = 0; f < 6; ++f)
    {
        const V3 q[4] = {s[faces[f][0]], s[faces[f][1]], s[faces[f][2]], s[faces[f][3]]};
        const float e = eclairage[f];
        quadrilatere(q, couleur(static_cast<int>(r * e), static_cast<int>(g * e), static_cast<int>(b * e)));
    }
}

static void ajouter32(std::vector<unsigned char>& v, std::uint32_t n)
{
    for (int d = 24; d >= 0; d -= 8) v.push_back(static_cast<unsigned char>(n >> d));
}

static void bloc(std::vector<unsigned char>& png, const char* type, const std::vector<unsigned char>& donnees)
{
    ajouter32(png, static_cast<std::uint32_t>(donnees.size()));
    std::vector<unsigned char> corps(type, type + 4);
    corps.insert(corps.end(), donnees.begin(), donnees.end());
    std::uint32_t crc = 0xFFFFFFFFu;
    for (unsigned char o : corps)
    {
        crc ^= o;
        for (int k = 0; k < 8; ++k) crc = (crc >> 1) ^ (0xEDB88320u & (0u - (crc & 1u)));
    }
    png.insert(png.end(), corps.begin(), corps.end());
    ajouter32(png, crc ^ 0xFFFFFFFFu);
}

static bool ecrirePng(const std::string& chemin)
{
    std::vector<unsigned char> brut;
    for (int y = 0; y < HAUTEUR; ++y)
    {
        brut.push_back(0);
        for (int x = 0; x < LARGEUR; ++x)
        {
            const std::uint32_t c = pixels[y * LARGEUR + x];
            brut.push_back((c >> 16) & 255);
            brut.push_back((c >> 8) & 255);
            brut.push_back(c & 255);
        }
    }
    std::vector<unsigned char> z = {0x78, 0x01};
    for (std::size_t debut = 0; debut < brut.size(); debut += 65535)
    {
        const std::size_t n = std::min<std::size_t>(65535, brut.size() - debut);
        z.push_back(debut + n == brut.size() ? 1 : 0);
        z.push_back(n & 255);
        z.push_back((n >> 8) & 255);
        z.push_back(~n & 255);
        z.push_back((~n >> 8) & 255);
        z.insert(z.end(), brut.begin() + debut, brut.begin() + debut + n);
    }
    std::uint32_t a = 1, b = 0;
    for (unsigned char o : brut) { a = (a + o) % 65521; b = (b + a) % 65521; }
    ajouter32(z, (b << 16) | a);

    std::vector<unsigned char> png = {137, 80, 78, 71, 13, 10, 26, 10};
    std::vector<unsigned char> entete;
    ajouter32(entete, LARGEUR);
    ajouter32(entete, HAUTEUR);
    entete.insert(entete.end(), {8, 2, 0, 0, 0});
    bloc(png, "IHDR", entete);
    bloc(png, "IDAT", z);
    bloc(png, "IEND", {});
    std::ofstream f(chemin, std::ios::binary);
    f.write(reinterpret_cast<const char*>(png.data()), static_cast<std::streamsize>(png.size()));
    return static_cast<bool>(f);
}

const int TAILLE_POSE = 7 * sizeof(float);
const int TAILLE_PAQUET = 8 + 3 * TAILLE_POSE;

static void remplir(unsigned char* paquet, std::uint32_t id, std::uint32_t numero, float mainX)
{
    float poses[21] = {0};
    poses[14] = mainX;                
    std::memcpy(paquet, &id, 4);
    std::memcpy(paquet + 4, &numero, 4);
    std::memcpy(paquet + 8, poses, sizeof(poses));
}

// Interpolation entre deux paquets (position en mm, i sur IMAGES_PAR_PAQUET).
static long long interpoler(long long depart, long long arrivee, int i)
{
    return depart + (arrivee - depart) * i / IMAGES_PAR_PAQUET;
}

// Plus rien n'arrive : on prolonge la derniere vitesse, 100 ms au plus.
static long long extrapoler(long long avant, long long dernier, long long depuisMs)
{
    const long long dt = std::min<long long>(depuisMs, BORNE_MS);
    return dernier + (dernier - avant) * dt / INTERVALLE_MS;
}

static void ecrire(std::vector<std::uint32_t>& cible, int x, int y, const std::string& texte, std::uint32_t teinte)
{
    static const char lettres[] = "ACEILNOPRSTV";
    static const unsigned char formes[12][7] = {
        {14, 17, 17, 31, 17, 17, 17}, {14, 17, 16, 16, 16, 17, 14}, {31, 16, 16, 30, 16, 16, 31},
        {14, 4, 4, 4, 4, 4, 14},      {16, 16, 16, 16, 16, 16, 31}, {17, 25, 21, 19, 17, 17, 17},
        {14, 17, 17, 17, 17, 17, 14}, {30, 17, 17, 30, 16, 16, 16}, {30, 17, 17, 30, 20, 18, 17},
        {15, 16, 16, 14, 1, 1, 30},   {31, 4, 4, 4, 4, 4, 4},       {17, 17, 17, 17, 17, 10, 4}};
    for (char c : texte)
    {
        const char* trouve = std::strchr(lettres, c);
        if (c != ' ' && trouve != nullptr)
        {
            const int g = static_cast<int>(trouve - lettres);
            for (int ligne = 0; ligne < 7; ++ligne)
                for (int col = 0; col < 5; ++col)
                    if (formes[g][ligne] & (16 >> col))
                        for (int k = 0; k < 9; ++k)
                            cible[(y + ligne * 3 + k / 3) * LARGEUR + x + col * 3 + k % 3] = teinte;
        }
        x += 18;
    }
}

static void rendreBande(const std::vector<long long>& positions, std::vector<std::uint32_t>& sortie, int haut)
{
    camera = {{0.45f, 1.45f, 1.6f}, {0, 0, 0, 1}};
    std::fill(profondeur.begin(), profondeur.end(), 0.0f);
    std::fill(pixels.begin(), pixels.end(), couleur(28, 30, 40));
    const Quat droit = {0, 0, 0, 1};
    boite({{0.75f, 1.70f, 0.0f}, droit}, {0, 0, 0}, {0.12f, 0.08f, 0.12f}, 30, 190, 230);   // tete
    boite({{-0.30f, 1.35f, 0.0f}, droit}, {0, 0, 0}, {0.035f, 0.025f, 0.10f}, 30, 190, 230); // main gauche
    for (long long mm : positions)
    {
        const Pose main = {{mm * 0.001f, 1.35f, 0.0f}, droit};
        boite(main, {0, 0, 0}, {0.030f, 0.025f, 0.10f}, 240, 140, 30);
    }
    std::copy(pixels.begin() + 120 * LARGEUR, pixels.begin() + 360 * LARGEUR, sortie.begin() + haut * LARGEUR);
}

int main()
{
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) return 1;

    SOCKET reception = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    SOCKET envoi = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    sockaddr_in adresse = {};
    adresse.sin_family = AF_INET;
    adresse.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    adresse.sin_port = 0;
    int taille = sizeof(adresse);
    if (bind(reception, reinterpret_cast<sockaddr*>(&adresse), sizeof(adresse)) != 0 ||
        getsockname(reception, reinterpret_cast<sockaddr*>(&adresse), &taille) != 0)
    {
        std::cout << "Reseau local indisponible\n";
        return 1;
    }

    unsigned char paquet[TAILLE_PAQUET];
    unsigned char recu[512];
    auto transmettre = [&]() -> int
    {
        sendto(envoi, reinterpret_cast<const char*>(paquet), TAILLE_PAQUET, 0,
               reinterpret_cast<const sockaddr*>(&adresse), sizeof(adresse));
        return recvfrom(reception, reinterpret_cast<char*>(recu), sizeof(recu), 0, nullptr, nullptr);
    };

    const int configurations[5][2] = {{2, 20}, {8, 20}, {16, 20}, {8, 72}, {16, 72}};
    std::ofstream debit("debit.txt");
    for (const auto& c : configurations)
    {
        const int personnes = c[0], cadence = c[1];
        long long total = 0;
        int octets = 0;
        const auto debut = std::chrono::steady_clock::now();
        for (int trame = 0; trame < cadence; ++trame)
        {
            std::this_thread::sleep_until(debut + std::chrono::microseconds(1000000LL * trame / cadence));
            for (int p = 0; p < personnes; ++p)
            {
                remplir(paquet, static_cast<std::uint32_t>(p + 1), static_cast<std::uint32_t>(trame + 1), 0.0f);
                const int n = transmettre();
                if (n <= 0) { std::cout << "Paquet perdu\n"; return 1; }
                octets = n;          
                total += n;
            }
        }
        debit << "personnes : " << personnes << ", cadence : " << cadence
              << ", octets : " << octets << ", debit : " << total << "\n";
        std::cout << "personnes : " << personnes << ", cadence : " << cadence
                  << ", octets : " << octets << ", debit : " << total << "\n";
    }

    std::vector<long long> recues;
    for (int k = 0; k < 4; ++k)
    {
        remplir(paquet, 1, static_cast<std::uint32_t>(k + 1), 0.3f * k);
        if (transmettre() != TAILLE_PAQUET) return 1;
        float x = 0.0f;
        std::memcpy(&x, recu + 8 + 14 * sizeof(float), sizeof(float));
        recues.push_back(std::llround(x * 1000.0f));
    }

    std::vector<long long> sans, avec;
    std::ofstream interpolation("interpolation.txt");
    int image = 0;
    for (std::size_t s = 1; s < recues.size(); ++s)
    {
        for (int i = 0; i < IMAGES_PAR_PAQUET; ++i, ++image)
        {
            const long long position = interpoler(recues[s - 1], recues[s], i);
            avec.push_back(position);
            sans.push_back(recues[s - 1]);
            interpolation << "image : " << image << ", fraction : " << i * 1000 / IMAGES_PAR_PAQUET
                          << ", position : " << position << "\n";
        }
    }
    avec.push_back(recues.back());
    sans.push_back(recues.back());
    interpolation << "image : " << image << ", fraction : 1000, position : " << recues.back() << "\n";

    const long long avant = recues[recues.size() - 2], dernier = recues.back();
    for (int depuis : {0, 25, 50, 75, 100, 150, 500})
        std::cout << "silence : " << depuis << " ms, position : " << extrapoler(avant, dernier, depuis) << "\n";

    std::vector<std::uint32_t> finale(LARGEUR * HAUTEUR);
    rendreBande(sans, finale, 0);
    rendreBande(avec, finale, 240);
    for (int x = 0; x < LARGEUR; ++x) finale[240 * LARGEUR + x] = couleur(255, 255, 255);
    ecrire(finale, 14, 14, "SANS INTERPOLATION", couleur(255, 90, 90));
    ecrire(finale, 14, 254, "AVEC INTERPOLATION", couleur(120, 230, 120));
    pixels = finale;
    const bool ok = ecrirePng("saccade.png");

    std::cout << (ok ? "debit.txt, interpolation.txt et saccade.png ecrits\n" : "Echec saccade.png\n");
    closesocket(envoi);
    closesocket(reception);
    WSACleanup();
    return 0;
}