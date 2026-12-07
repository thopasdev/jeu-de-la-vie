#ifndef GRILLE_H
#define GRILLE_H

#include <vector>
#include "2grille/cellule.h"

class Grille {
private:
    int lignes;
    int colonnes;
    std::vector<std::vector<Cellule>> cellules;
    bool torique = false;   //relie les bords

public:
    //constru l x c cellules, toutes mortes
    Grille(int l, int c) {
        lignes = l;
        colonnes = c;
        cellules = std::vector<std::vector<Cellule>>(l, std::vector<Cellule>(c));
    }
    void setTorique(bool t) { torique = t; }

    //taille grille
    int getLignes() const { return lignes; }
    int getColonnes() const { return colonnes; }

    //vérif dépasse pas
    bool estdansGrille(int l, int c) const {
        return l >= 0 && l < lignes
            && c >= 0 && c < colonnes;
    }

    //case vivante ?
    bool estVivante(int l, int c) const {
        if (!estdansGrille(l, c)) return false;
        return cellules[l][c].estVivant();
    }

    //change la case (hors grille = ignore)
    void setEtat(int l, int c, const EtatCellule* e) {
        if (!estdansGrille(l, c)) return;
        cellules[l][c].setEtat(e);
    }

    //1 si vivante, 0 sinon (pour additionner)
    int valeur(int l, int c) const {
        if (torique) {
            l = (l + lignes) % lignes;
            c = (c + colonnes) % colonnes;
        }
        if (estVivante(l, c)) return 1;
        return 0;
    }

    //nombre de voisines vivantes (utilise par le Jeu pour la regle)
    int compterVoisines(int l, int c) const {
        return valeur(l-1, c-1) + valeur(l-1, c) + valeur(l-1, c+1)   //ligne du dessus
             + valeur(l,   c-1)                + valeur(l,   c+1)   //meme ligne
             + valeur(l+1, c-1) + valeur(l+1, c) + valeur(l+1, c+1);  //ligne du dessous
    }

    //meme taille et memes cases ?
    bool estEgale(const Grille& autre) const {
        if (lignes != autre.getLignes() || colonnes != autre.getColonnes()) return false;
        for (int l = 0; l < lignes; l++) {
            for (int c = 0; c < colonnes; c++) {
                if (estVivante(l, c) != autre.estVivante(l, c)) return false;
            }
        }
        return true;
    }
};

#endif