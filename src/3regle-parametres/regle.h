#ifndef REGLE_H
#define REGLE_H

#include "1etatcellule/etatcellule.h"

class Regle {
public:
    virtual ~Regle() {}
    virtual const EtatCellule* prochainEtat(const EtatCellule* actuel, int voisines) const = 0;
};

// Regle Conway
class RegleConway : public Regle {
public:
    const EtatCellule* prochainEtat(const EtatCellule* actuel, int voisines) const override {
        if (actuel->estVivant()) {
            // Survie vivant
            if (voisines == 2 || voisines == 3) return &VIVANT;
            return &MORT;
        } else {
            // Naissance vivant
            if (voisines == 3) return &VIVANT;
            return &MORT;
        }
    }
};

#endif