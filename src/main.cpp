#include <iostream>
#include "1etatcellule/etatcellule.h"
#include "2grille/grille.h"


/* test etatCellule
int main () {
    EtatCellule*e = new EtatVivant(); 
    std::cout << e->estVivant() << std::endl;
    delete e; 
    return 0;
}
*/


int main() {
//la c'est la taille de la grille     ( à garder pour le main)
    Grille g(6,7);
//test des méthodes (ajout dans la grille)
    std::cout << g.getLignes() << " " << g.getColonnes() << std::endl;
    std::cout << g.estVivante(2, 3) << std::endl;
    g.setEtat(2, 3, &VIVANT);
    std::cout << g.estVivante(2, 3) << std::endl;


    // Afficher toute la grille
    for (int l = 0; l < g.getLignes(); l++) {
        for (int c = 0; c < g.getColonnes(); c++) {
            std::cout << g.estVivante(l, c) << " ";
        }
        std::cout << std::endl;
    }

    //test compterVoisines
    std::cout << "Voisines de (2,2) : " << g.compterVoisines(2, 2) << std::endl;   // 1


    //test estEgale
    Grille a(3, 3);
    Grille b(3, 3);
    std::cout << "a et b vides : " << a.estEgale(b) << std::endl;              // 1

    return 0;
}