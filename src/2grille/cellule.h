#ifndef Cellule_H
#define Cellule_H

#include "1etatcellule/etatcellule.h"

class Cellule{

private: // récup Vivant ou Mort
const EtatCellule* etat; 
    
public:

//constructeur
Cellule() {etat = &MORT;}

//get setter
bool estVivant() const {return etat->estVivant();}
void setEtat(const EtatCellule* e) {etat = e;}

}; 


#endif