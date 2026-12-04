#ifndef AFFICHAGE_H
#define AFFICHAGE_H

#include "2grille/grille.h"

class Affichage {
public:
    virtual ~Affichage() {}
    virtual void afficher(const Grille& grille, int iteration) = 0;
};

#endif
