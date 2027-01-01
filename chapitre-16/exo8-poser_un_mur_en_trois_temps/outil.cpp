// Outil de pose de mur : viser, tenir, relacher.
// Aucun appel au moteur ici : le dessin passe par une fonction fournie par main.cpp.
#include <math.h>

namespace outilmur {

const float PAS = 0.10f;       // pas d'aimantation : 10 cm
const float HAUTEUR = 2.5f;    // hauteur d'un mur
const float EPAISSEUR = 0.10f;
const int MAX_MURS = 64;

struct Point { float x; float z; };
struct Mur { Point a; Point b; };

// Les DONNEES : seuls les murs reellement poses.
struct Monde {
    Mur murs[MAX_MURS];
    int nombre = 0;
};

// Le FANTOME : il vit a cote des donnees.
struct Fantome {
    bool enCours = false;
    Mur mur = {{0.f, 0.f}, {0.f, 0.f}};
};

inline float Aimanter(float v, bool libre) {
    if (libre) {
        return v;
    }
    return floorf(v / PAS + 0.5f) * PAS;
}

inline float Longueur(const Mur& m) {
    const float dx = m.b.x - m.a.x;
    const float dz = m.b.z - m.a.z;
    return sqrtf(dx * dx + dz * dz);
}

// current = niveau, changed = front. Rend vrai quand un mur est cree.
inline bool Avancer(Monde& monde, Fantome& f, bool current, bool changed,
                    bool active, bool libre, Point vise) {
    if (!active) {             // manette eteinte : on abandonne, sans creer
        f.enCours = false;
        return false;
    }
    const Point p = {Aimanter(vise.x, libre), Aimanter(vise.z, libre)};

    if (current && changed) {              // front montant : premier coin
        f.enCours = true;
        f.mur.a = p;
        f.mur.b = p;
    } else if (f.enCours && current) {     // niveau : le fantome suit la main
        f.mur.b = p;
    } else if (f.enCours && !current) {    // relachement : le mur entre dans les donnees
        f.enCours = false;
        if (monde.nombre < MAX_MURS && Longueur(f.mur) >= PAS * 0.5f) {
            monde.murs[monde.nombre] = f.mur;
            ++monde.nombre;
            return true;
        }
    }
    return false;
}

// boite(cx, cy, cz, sx, sy, sz, lacetRadians, rouge, vert, bleu)
template <typename Boite>
inline void DessinerMur(const Mur& m, float hauteur, float r, float v, float b, Boite boite) {
    const float longueur = Longueur(m);
    const float lacet = atan2f(-(m.b.z - m.a.z), m.b.x - m.a.x);
    boite((m.a.x + m.b.x) * 0.5f, hauteur * 0.5f, (m.a.z + m.b.z) * 0.5f,
          longueur, hauteur, EPAISSEUR, lacet, r, v, b);
}

template <typename Boite>
inline void Dessiner(const Monde& monde, const Fantome& f, Boite boite) {
    for (int i = 0; i < monde.nombre; ++i) {
        DessinerMur(monde.murs[i], HAUTEUR, 0.80f, 0.45f, 0.25f, boite);
    }
    if (!f.enCours) {
        return;
    }
    // Grille au sol : seulement pendant la construction.
    for (int i = -20; i <= 20; ++i) {
        const float c = i * PAS;
        boite(c, 0.006f, 0.f, 0.006f, 0.004f, 4.f, 0.f, 0.15f, 0.55f, 0.90f);
        boite(0.f, 0.006f, c, 4.f, 0.004f, 0.006f, 0.f, 0.15f, 0.55f, 0.90f);
    }
    // Le fantome : plus bas et d'une autre couleur qu'un vrai mur.
    DessinerMur(f.mur, 1.0f, 0.20f, 0.90f, 0.90f, boite);
}

// Geste rejoue image par image, pour des captures reproductibles.
// relacher = false : le geste reste en cours (apercu.png).
inline void Rejouer(Monde& monde, Fantome& f, int image, bool relacher, bool libre) {
    const Point depart = {-1.23f, -1.47f};
    const Point fin = {0.87f, -1.52f};
    const bool appui = image >= 30 && (!relacher || image < 150);
    const bool front = image == 30 || (relacher && image == 150);
    float t = (image - 30) / 90.f;
    if (t < 0.f) t = 0.f;
    if (t > 1.f) t = 1.f;
    const Point vise = {depart.x + (fin.x - depart.x) * t,
                        depart.z + (fin.z - depart.z) * t};
    Avancer(monde, f, appui, front, true, libre, vise);
}

} // namespace outilmur
