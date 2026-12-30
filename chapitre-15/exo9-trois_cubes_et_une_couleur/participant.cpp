#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <winsock2.h>
#include <windows.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

const int LARGEUR = 640;
const int HAUTEUR = 480;
const unsigned short PORT = 7780;

struct V3 { float x, y, z; };
static V3 operator+(V3 a, V3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
static V3 operator-(V3 a, V3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
static V3 operator*(V3 a, float s) { return {a.x * s, a.y * s, a.z * s}; }
static V3 croix(V3 a, V3 b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }

struct Quat { float x, y, z, w; };
static Quat operator*(Quat a, Quat b)
{
    return {a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y,
            a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x,
            a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w,
            a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z};
}
static V3 tourner(Quat q, V3 v)
{
    const V3 u = {q.x, q.y, q.z};
    const V3 t = croix(u, v) * 2.0f;
    return v + t * q.w + croix(u, t);
}
static Quat lacetTangage(float lacet, float tangage)
{
    const Quat qy = {0.0f, std::sin(lacet * 0.5f), 0.0f, std::cos(lacet * 0.5f)};
    const Quat qx = {std::sin(tangage * 0.5f), 0.0f, 0.0f, std::cos(tangage * 0.5f)};
    return qy * qx;   
}

struct Pose { V3 position; Quat orientation; };
struct Participant
{
    std::string nom;
    int numero = 1;
    long long sequence = 0;
    ULONGLONG vu = 0;
    Pose tete, gauche, droite;
};

static std::uint32_t* pixels = nullptr;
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

static void dessinerPersonne(const Participant& p)
{
    static const int teintes[3][3] = {{240, 140, 30}, {30, 190, 230}, {80, 210, 80}};
    const int* t = teintes[(p.numero - 1) % 3];
    boite(p.tete, {0, 0, 0}, {0.12f, 0.08f, 0.12f}, t[0], t[1], t[2]);       
    boite(p.tete, {0, 0, -0.155f}, {0.05f, 0.025f, 0.03f}, 255, 255, 255);   
    boite(p.gauche, {0, 0, 0}, {0.035f, 0.025f, 0.10f}, t[0], t[1], t[2]);    
    boite(p.droite, {0, 0, 0}, {0.035f, 0.025f, 0.10f}, t[0], t[1], t[2]);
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

static void ecrirePose(std::ostream& s, const Pose& p)
{
    s << ' ' << p.position.x << ' ' << p.position.y << ' ' << p.position.z
      << ' ' << p.orientation.x << ' ' << p.orientation.y << ' ' << p.orientation.z << ' ' << p.orientation.w;
}

static bool lirePose(std::istream& s, Pose& p)
{
    return static_cast<bool>(s >> p.position.x >> p.position.y >> p.position.z
                               >> p.orientation.x >> p.orientation.y >> p.orientation.z >> p.orientation.w);
}

static void diffuser(SOCKET s, const std::string& message)
{
    sockaddr_in cible = {};
    cible.sin_family = AF_INET;
    cible.sin_addr.s_addr = htonl(INADDR_BROADCAST);
    cible.sin_port = htons(PORT);
    sendto(s, message.c_str(), static_cast<int>(message.size()), 0,
           reinterpret_cast<const sockaddr*>(&cible), sizeof(cible));
}

static LRESULT CALLBACK procedure(HWND f, UINT m, WPARAM w, LPARAM l)
{
    if (m == WM_DESTROY) { PostQuitMessage(0); return 0; }
    return DefWindowProcA(f, m, w, l);
}

static bool enfoncee(int touche) { return (GetAsyncKeyState(touche) & 0x8000) != 0; }

int main(int argc, char** argv)
{
    if (argc < 3)
    {
        std::cout << "Usage : participant.exe nom numero(1,2,3) [--sans-filtre]\n";
        return 1;
    }
    const std::string monNom = argv[1];
    const int numero = std::max(1, std::min(3, std::atoi(argv[2])));
    const bool filtrer = !(argc >= 4 && std::string(argv[3]) == "--sans-filtre");

    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) return 1;
    SOCKET s = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    BOOL oui = TRUE;
    setsockopt(s, SOL_SOCKET, SO_REUSEADDR, reinterpret_cast<const char*>(&oui), sizeof(oui));
    setsockopt(s, SOL_SOCKET, SO_BROADCAST, reinterpret_cast<const char*>(&oui), sizeof(oui));
    sockaddr_in local = {};
    local.sin_family = AF_INET;
    local.sin_addr.s_addr = htonl(INADDR_ANY);
    local.sin_port = htons(PORT);
    u_long nonBloquant = 1;
    if (bind(s, reinterpret_cast<const sockaddr*>(&local), sizeof(local)) != 0 ||
        ioctlsocket(s, FIONBIO, &nonBloquant) != 0)
    {
        std::cout << "Impossible d'ouvrir le port " << PORT << "\n";
        return 1;
    }
    const std::string monId = std::to_string(GetCurrentProcessId()) + "-" + std::to_string(GetTickCount64());

    WNDCLASSA classe = {};
    classe.lpfnWndProc = procedure;
    classe.hInstance = GetModuleHandleA(nullptr);
    classe.lpszClassName = "Participant";
    classe.hCursor = LoadCursor(nullptr, IDC_ARROW);
    RegisterClassA(&classe);
    RECT r = {0, 0, LARGEUR, HAUTEUR};
    const DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    AdjustWindowRect(&r, style, FALSE);
    const std::string titre = "Vue de " + monNom;
    HWND fenetre = CreateWindowExA(0, "Participant", titre.c_str(), style | WS_VISIBLE,
                                   40 + (numero - 1) * 340, 60 + (numero - 1) * 60,
                                   r.right - r.left, r.bottom - r.top, nullptr, nullptr, classe.hInstance, nullptr);

    BITMAPINFO info = {};
    info.bmiHeader.biSize = sizeof(info.bmiHeader);
    info.bmiHeader.biWidth = LARGEUR;
    info.bmiHeader.biHeight = -HAUTEUR;  
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    HDC ecran = GetDC(fenetre);
    HDC memoire = CreateCompatibleDC(ecran);
    void* adresse = nullptr;
    HBITMAP image = CreateDIBSection(memoire, &info, DIB_RGB_COLORS, &adresse, nullptr, 0);
    if (fenetre == nullptr || image == nullptr) return 1;
    SelectObject(memoire, image);
    pixels = static_cast<std::uint32_t*>(adresse);

    const float places[3][2] = {{0.0f, 1.0f}, {-0.866f, -0.5f}, {0.866f, -0.5f}};
    float x = places[numero - 1][0], z = places[numero - 1][1];
    float lacet = std::atan2(x, z), tangage = -0.25f, hauteurMains = 0.0f, angleMains = 0.0f;

    std::map<std::string, Participant> autres;
    long long sequence = 0;
    ULONGLONG avant = GetTickCount64();
    bool pAvant = false, continuer = true;
    long long captureDemandee = 0;

    while (continuer)
    {
        MSG message;
        while (PeekMessageA(&message, nullptr, 0, 0, PM_REMOVE))
        {
            if (message.message == WM_QUIT) continuer = false;
            TranslateMessage(&message);
            DispatchMessageA(&message);
        }

        const ULONGLONG maintenant = GetTickCount64();
        float dt = static_cast<float>(maintenant - avant) * 0.001f;
        avant = maintenant;
        dt = std::min(dt, 0.1f);

        if (GetForegroundWindow() == fenetre)
        {
            if (enfoncee(VK_LEFT)) lacet += 1.5f * dt;
            if (enfoncee(VK_RIGHT)) lacet -= 1.5f * dt;
            if (enfoncee(VK_UP)) tangage += 1.2f * dt;
            if (enfoncee(VK_DOWN)) tangage -= 1.2f * dt;
            const float ax = -std::sin(lacet), az = -std::cos(lacet);
            if (enfoncee('I')) { x += ax * dt; z += az * dt; }
            if (enfoncee('K')) { x -= ax * dt; z -= az * dt; }
            if (enfoncee('J')) { x += az * dt; z -= ax * dt; }
            if (enfoncee('L')) { x -= az * dt; z += ax * dt; }
            if (enfoncee('R')) hauteurMains += 0.5f * dt;
            if (enfoncee('F')) hauteurMains -= 0.5f * dt;
            if (enfoncee('T')) angleMains += 1.5f * dt;
            if (enfoncee('G')) angleMains -= 1.5f * dt;
            const bool p = enfoncee('P');
            if (p && !pAvant)
            {
                captureDemandee = static_cast<long long>(maintenant);
                diffuser(s, "CAP " + monId + " " + std::to_string(captureDemandee));
            }
            pAvant = p;
        }
        tangage = std::max(-1.55f, std::min(1.55f, tangage));

        Participant moi;
        moi.nom = monNom;
        moi.numero = numero;
        moi.tete = {{x, 1.6f, z}, lacetTangage(lacet, tangage)};
        const Quat corps = lacetTangage(lacet, 0.0f);
        const Quat mains = lacetTangage(lacet, angleMains);
        moi.gauche = {V3{x, 1.35f + hauteurMains, z} + tourner(corps, {-0.25f, 0.0f, -0.30f}), mains};
        moi.droite = {V3{x, 1.35f + hauteurMains, z} + tourner(corps, {0.25f, 0.0f, -0.30f}), mains};

        std::ostringstream paquet;
        paquet << "POSE " << monId << ' ' << monNom << ' ' << numero << ' ' << ++sequence;
        ecrirePose(paquet, moi.tete);
        ecrirePose(paquet, moi.gauche);
        ecrirePose(paquet, moi.droite);
        diffuser(s, paquet.str());

        for (int i = 0; i < 256; ++i)
        {
            char tampon[1024];
            const int n = recvfrom(s, tampon, sizeof(tampon), 0, nullptr, nullptr);
            if (n == SOCKET_ERROR)
            {
                if (WSAGetLastError() == WSAEWOULDBLOCK) break;
                continue;
            }
            std::istringstream lecture(std::string(tampon, static_cast<std::size_t>(n)));
            std::string type, id;
            lecture >> type >> id;
            if (filtrer && id == monId) continue;
            if (type == "CAP")
            {
                long long demande = 0;
                if (id != monId && lecture >> demande) captureDemandee = demande;
                continue;
            }
            Participant p;
            if (type != "POSE" || !(lecture >> p.nom >> p.numero >> p.sequence) || p.numero < 1 ||
                !lirePose(lecture, p.tete) || !lirePose(lecture, p.gauche) || !lirePose(lecture, p.droite))
                continue;
            Participant& ancien = autres[id];
            if (p.sequence <= ancien.sequence) continue;  
            p.vu = maintenant;
            ancien = p;
        }
        for (auto it = autres.begin(); it != autres.end();)
        {
            if (maintenant - it->second.vu > 3000) it = autres.erase(it);
            else ++it;
        }

        camera = moi.tete;
        std::fill(profondeur.begin(), profondeur.end(), 0.0f);
        std::fill(pixels, pixels + LARGEUR * HAUTEUR, couleur(28, 30, 40));
        const Pose origine = {{0, 0, 0}, {0, 0, 0, 1}};
        for (int i = -8; i < 8; ++i)
            for (int j = -8; j < 8; ++j)
            {
                const int g = ((i + j) & 1) ? 90 : 70;
                const float a = i * 0.5f, b = j * 0.5f;
                const V3 carreau[4] = {{a, 0, b}, {a + 0.5f, 0, b}, {a + 0.5f, 0, b + 0.5f}, {a, 0, b + 0.5f}};
                quadrilatere(carreau, couleur(g, g, g));
            }
        boite(origine, {0, 0.35f, 0}, {0.08f, 0.35f, 0.08f}, 150, 120, 90);  
        for (const auto& paire : autres) dessinerPersonne(paire.second);

        std::string texte = "Vue de " + monNom + " - visibles : " + std::to_string(autres.size());
        if (captureDemandee != 0) texte += " - instant " + std::to_string(captureDemandee);
        SetBkMode(memoire, TRANSPARENT);
        SetTextColor(memoire, RGB(255, 255, 255));
        TextOutA(memoire, 10, 10, texte.c_str(), static_cast<int>(texte.size()));
        GdiFlush();

        if (captureDemandee != 0)
        {
            const std::string fichier = numero == 1 ? "vue-a.png" : numero == 2 ? "vue-b.png" : "vue-c.png";
            std::cout << (ecrirePng(fichier) ? "Capture ecrite : " : "Echec : ") << fichier << std::endl;
            captureDemandee = 0;
        }
        BitBlt(ecran, 0, 0, LARGEUR, HAUTEUR, memoire, 0, 0, SRCCOPY);
        Sleep(15);
    }

    closesocket(s);
    WSACleanup();
    DeleteObject(image);
    DeleteDC(memoire);
    ReleaseDC(fenetre, ecran);
    return 0;
}