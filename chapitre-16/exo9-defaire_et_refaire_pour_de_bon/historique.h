// Historique a deux piles : chaque commande porte l'etat d'avant ET d'apres.
#pragma once
#include <stdio.h>

namespace histo {

const int MAX_ELEMENTS = 64;
const int MAX_COMMANDES = 64;

struct Element {
    bool present = false;
    float x = 0.f, y = 0.f, z = 0.f;     // centre
    float sx = 0.f, sy = 0.f, sz = 0.f;  // taille
    float r = 0.f, v = 0.f, b = 0.f;     // teinte
};

struct Commande {
    int id = 0;
    Element avant;
    Element apres;
};

struct Pile {
    Commande c[MAX_COMMANDES];
    int n = 0;
    void Empiler(const Commande &cmd) { if (n < MAX_COMMANDES) c[n++] = cmd; }
    Commande Depiler() { return c[--n]; }
};

struct Lieu {
    Element elements[MAX_ELEMENTS];
    int prochainId = 0;  // monte toujours, jamais reutilise
    Pile faites;
    Pile defaites;

    int Compter() const {
        int total = 0;
        for (int i = 0; i < prochainId; ++i) {
            if (elements[i].present) ++total;
        }
        return total;
    }

    // Action NEUVE : elle vide la pile de refaire.
    void Executer(int id, const Element &apres) {
        Commande cmd;
        cmd.id = id;
        cmd.avant = elements[id];
        cmd.apres = apres;
        elements[id] = apres;
        faites.Empiler(cmd);
        defaites.n = 0;
    }

    int Poser(Element e) {
        if (prochainId >= MAX_ELEMENTS) return -1;
        const int id = prochainId++;
        e.present = true;
        Executer(id, e);
        return id;
    }

    void Deplacer(int id, float x, float z) {
        if (!elements[id].present) return;
        Element e = elements[id];
        e.x = x;
        e.z = z;
        Executer(id, e);
    }

    void Supprimer(int id) {
        if (!elements[id].present) return;
        Element e = elements[id];
        e.present = false;
        Executer(id, e);
    }

    bool Annuler() {
        if (faites.n == 0) return false;
        const Commande cmd = faites.Depiler();
        elements[cmd.id] = cmd.avant;
        defaites.Empiler(cmd);
        return true;
    }

    bool Refaire() {
        if (defaites.n == 0) return false;
        const Commande cmd = defaites.Depiler();
        elements[cmd.id] = cmd.apres;
        faites.Empiler(cmd);
        return true;
    }
};

inline Element Objet(float x, float y, float z, float sx, float sy, float sz,
                     float r, float v, float b) {
    Element e;
    e.x = x; e.y = y; e.z = z;
    e.sx = sx; e.sy = sy; e.sz = sz;
    e.r = r; e.v = v; e.b = b;
    return e;
}

const int NB_ACTIONS = 15;

// Joue l'action numero i (1 a 15). Ids : 0=mur A, 1=mur B, 2=meuble C, 3=meuble D.
// journal peut valoir nullptr.
inline void Jouer(Lieu &l, int i, const char *journal) {
    const char *nom = "";
    bool ok = true;
    switch (i) {
        case 1:  nom = "ANNULER"; ok = l.Annuler(); break;  // refusee : rien avant
        case 2:  nom = "POSER"; l.Poser(Objet(-1.1f, 0.6f, -0.8f, 0.8f, 1.2f, 0.1f, 0.85f, 0.35f, 0.25f)); break;
        case 3:  nom = "POSER"; l.Poser(Objet(0.f, 0.6f, -0.8f, 0.8f, 1.2f, 0.1f, 0.25f, 0.45f, 0.90f)); break;
        case 4:  nom = "POSER"; l.Poser(Objet(-0.7f, 0.25f, 0.1f, 0.5f, 0.5f, 0.5f, 0.25f, 0.80f, 0.35f)); break;
        case 5:  nom = "POSER"; l.Poser(Objet(0.5f, 0.4f, 0.1f, 0.4f, 0.8f, 0.4f, 0.65f, 0.30f, 0.85f)); break;
        case 6:  nom = "DEPLACER"; l.Deplacer(2, -0.1f, 0.3f); break;
        case 7:  nom = "SUPPRIMER"; l.Supprimer(1); break;
        case 8:
        case 9:
        case 10:
        case 11: nom = "ANNULER"; ok = l.Annuler(); break;
        case 12: nom = "REFAIRE"; ok = l.Refaire(); break;
        case 13: nom = "POSER"; l.Poser(Objet(0.f, 0.15f, 0.7f, 1.0f, 0.3f, 0.4f, 0.95f, 0.80f, 0.20f)); break;
        case 14: nom = "REFAIRE"; ok = l.Refaire(); break;  // refusee : refaire efface
        case 15: nom = "ANNULER"; ok = l.Annuler(); break;
        default: return;
    }
    if (journal != nullptr) {
        FILE *f = fopen(journal, i == 1 ? "w" : "a");
        if (f != nullptr) {
            fprintf(f, "action : %s%s, elements : %d, faites : %d, defaites : %d\n",
                    nom, ok ? "" : " REFUSE", l.Compter(), l.faites.n, l.defaites.n);
            fclose(f);
        }
    }
}

} // namespace histo
