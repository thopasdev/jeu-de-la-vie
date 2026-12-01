#ifndef GRILLE_H
#define GRILLE_H

#include <vector>
#include "2grille/cellule.h"

class Grille {
private:
    int lignes;
    int colonnes;
    std::vector<std::vector<Cellule>> cellules;

public:
    // l c grille
    Grille(int l, int c) {
        lignes = l;
        colonnes = c;
        cellules = std::vector<std::vector<Cellule>>(l, std::vector<Cellule>(c));
    }

    // taille grille
    int getLignes() const { return lignes; }
    int getColonnes() const { return colonnes; }

    // case
    bool estVivante(int l, int c) const { return cellules[l][c].estVivant(); }
    void setEtat(int l, int c, const EtatCellule* e) { cellules[l][c].setEtat(e); }
};
#endif