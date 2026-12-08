#include <iostream>
#include "1etatcellule/etatcellule.h"
#include "2grille/grille.h"
#include "3regle-parametres/regle.h"
#include "4fichiers/lecteurfichiers.h"
#include "5affichage/affichageconsole.h"
#include "6jeu/jeu.h"

//test unitaire : depart + n tours = attendue ?
bool testIterations(const Grille& depart, const Grille& attendue, int n) {
    RegleConway conway;
    Jeu jeu(depart, &conway, nullptr, n);   //nullptr = pas d'affichage
    jeu.avancer(n);
    return jeu.getGrille().estEgale(attendue);
}

int main() {
    //etats
    std::cout << "VIVANT : " << VIVANT.estVivant() << std::endl;            // 1
    std::cout << "MORT : " << MORT.estVivant() << std::endl;                // 0

    //cellule nait morte puis vivante
    Cellule cell;
    cell.setEtat(&VIVANT);
    std::cout << "Cellule : " << cell.estVivant() << std::endl;             // 1

    //grille + clignotant (3 cases en ligne)
    Grille g(5, 5);
    g.setEtat(2, 1, &VIVANT);
    g.setEtat(2, 2, &VIVANT);
    g.setEtat(2, 3, &VIVANT);

    // taille grille
    std::cout << "Taille : " << g.getLignes() << " x " << g.getColonnes() << std::endl;  // 5 x 5
    // case
    std::cout << "Case (2,2) : " << g.estVivante(2, 2) << std::endl;                    // 1
    //hors grille
    std::cout << "Dans la grille (9,9) : " << g.estdansGrille(9, 9) << std::endl;       // 0
    //voisines au dessus du milieu
    std::cout << "Voisines de (1,2) : " << g.compterVoisines(1, 2) << std::endl;        // 3
    //compare grille
    std::cout << "Egale a elle-meme : " << g.estEgale(g) << std::endl;                  // 1

    //regle conway
    RegleConway conway;
    std::cout << "Morte + 3 voisines : " << conway.prochainEtat(&MORT, 3)->estVivant() << std::endl;  // 1

    //lecteur fichier + console + jeu
    try {
        LecteurFichier lecteur;
        Grille lue = lecteur.lire("grilles/clignotant.txt");
        std::cout << "Fichier lu = clignotant : " << lue.estEgale(g) << std::endl;      // 1

        // ecrit iteration 0 a 3 dans clignotant_out
        AffichageConsole console("grilles/clignotant.txt");
        Jeu jeu(lue, &conway, &console, 4);
        jeu.lancer();
    } catch (const std::exception& e) {
        std::cout << "Erreur : " << e.what() << std::endl;
    }

    //test unitaire : clignotant
    Grille vertical(5, 5);          //resultat attendu apres 1 tour
    vertical.setEtat(1, 2, &VIVANT);
    vertical.setEtat(2, 2, &VIVANT);
    vertical.setEtat(3, 2, &VIVANT);

    std::cout << "1 tour -> vertical : " << testIterations(g, vertical, 1) << std::endl;   // 1
    std::cout << "2 tours -> pareil : " << testIterations(g, g, 2) << std::endl;           // 1
    std::cout << "1 tour -> pareil : " << testIterations(g, g, 1) << std::endl;            // 0

    return 0;
}