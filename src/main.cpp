#include <iostream>
#include "1etatcellule/etatcellule.h"
#include "2grille/grille.h"
#include "3regle-parametres/regle.h"

int main() {
    // la c'est la taille de la grille     ( à garder pour le main)
    Grille g(6, 7);

    // test des méthodes (ajout dans la grille)
    std::cout << g.getLignes() << " " << g.getColonnes() << std::endl;
    std::cout << g.estVivante(2, 3) << std::endl;
    g.setEtat(2, 3, &VIVANT);
    std::cout << g.estVivante(2, 3) << std::endl;

    // clignotant (3 cases en ligne)
    g.setEtat(2, 2, &VIVANT);
    g.setEtat(2, 4, &VIVANT);

    // Afficher toute la grille
    for (int l = 0; l < g.getLignes(); l++) {
        for (int c = 0; c < g.getColonnes(); c++) {
            std::cout << g.estVivante(l, c) << " ";
        }
        std::cout << std::endl;
    }

    // test de compterVoisines
    std::cout << "Voisines de (2,2) : " << g.compterVoisines(2, 2) << std::endl;   // 1
    std::cout << "Voisines de (2,3) : " << g.compterVoisines(2, 3) << std::endl;   // 2
    std::cout << "Voisines de (1,3) : " << g.compterVoisines(1, 3) << std::endl;   // 3
    std::cout << "Voisines de (0,0) : " << g.compterVoisines(0, 0) << std::endl;   // 0

    // test de estEgale
    Grille a(3, 3);
    Grille b(3, 3);
    std::cout << "a et b vides : " << a.estEgale(b) << std::endl;              // 1
    b.setEtat(1, 1, &VIVANT);
    std::cout << "b modifiee : " << a.estEgale(b) << std::endl;                // 0

    // test de la règle de Conway (toute seule, sans grille)
    RegleConway regle;
    std::cout << "Morte + 3 voisines   : " << regle.prochainEtat(&MORT,   3)->estVivant() << std::endl;  // 1
    std::cout << "Morte + 2 voisines   : " << regle.prochainEtat(&MORT,   2)->estVivant() << std::endl;  // 0
    std::cout << "Vivante + 2 voisines : " << regle.prochainEtat(&VIVANT, 2)->estVivant() << std::endl;  // 1
    std::cout << "Vivante + 3 voisines : " << regle.prochainEtat(&VIVANT, 3)->estVivant() << std::endl;  // 1
    std::cout << "Vivante + 1 voisine  : " << regle.prochainEtat(&VIVANT, 1)->estVivant() << std::endl;  // 0
    std::cout << "Vivante + 4 voisines : " << regle.prochainEtat(&VIVANT, 4)->estVivant() << std::endl;  // 0

    return 0;
}