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
    // grille (lignes, colonnes)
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

    //condition grille valeur 
    bool estdansGrille(int l, int c) const {
        return l >= 0 && l < lignes //-1 et ligne>grille 
        && c >= 0 && c < colonnes; //-1 et colonne>grille
    }

    // Repere case vivante ou morte ou horsgrille
    int valeur(int l, int c) const {
        if (!estdansGrille(l, c)) return 0;
        if (estVivante(l, c)) return 1;
        return 0;
    }

    // Nombre vivantes autour de case (connectée à regle)
    int compterVoisines(int l, int c) const {
        return valeur(l-1, c-1) + valeur(l-1, c) + valeur(l-1, c+1) // ligne de dessus 
             + valeur(l,   c-1)                + valeur(l,   c+1)  // ligne middle 
             + valeur(l+1, c-1) + valeur(l+1, c) + valeur(l+1, c+1); // ligne dessous
    }
    // Compare avec une autre grille : même taille et mêmes cases ?
    bool estEgale(const Grille& autre) const {
        if (lignes != autre.getLignes() || colonnes != autre.getColonnes()) {
            return false;
        }
        for (int l = 0; l < lignes; l++) {
            for (int c = 0; c < colonnes; c++) {
                if (estVivante(l, c) != autre.estVivante(l, c)) {
                    return false;
                }
            }
        }
        return true;
    }
};

#endif