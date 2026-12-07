#ifndef CELLULE_H
#define CELLULE_H

#include "1etatcellule/etatcellule.h"

class Cellule {
private:
    const EtatCellule* etat;   //cle vers VIVANT ou MORT

public:
    //constructeur : nait morte
    Cellule() { etat = &MORT; }

    //getter et setter prend et change son etat
    bool estVivant() const { return etat->estVivant(); }
    void setEtat(const EtatCellule* e) { etat = e; }
};

#endif