#ifndef AFFICHAGE_H
#define AFFICHAGE_H

#include "2grille/grille.h"

class Affichage {
public:
    virtual ~Affichage() {}
    virtual void afficher(const Grille& grille, int iteration) = 0;
    
    //ajout sfml : par defaut ouvert + rien a la fin (la console garde ca)
    virtual bool estOuvert() const { return true; }
    virtual void terminer() {}

};

#endif
