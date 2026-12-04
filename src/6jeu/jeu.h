#ifndef JEU_H
#define JEU_H

#include <iostream>
#include "2grille/grille.h"
#include "3regle-parametres/regle.h"
#include "5affichage/affichage.h"


class Jeu {
private:
    Grille grille;
    const Regle* regle;
    Affichage* affichage;// console ou graphique
    int maxIterations;

public:
    Jeu(const Grille& g, const Regle* r, Affichage* a, int max)
        : grille(g), regle(r), affichage(a), maxIterations(max) {}
    Grille calculerSuivante() const {
        Grille suivante(grille.getLignes(), grille.getColonnes());

        for (int l = 0; l < grille.getLignes(); l++) {
            for (int c = 0; c < grille.getColonnes(); c++) {
                int n = grille.compterVoisines(l, c);
                const EtatCellule* actuel = &MORT;        // par défaut : morte
                if (grille.estVivante(l, c)) {actuel = &VIVANT;}
                const EtatCellule* nouveau = regle->prochainEtat(actuel, n);
                suivante.setEtat(l, c, nouveau);
            }
        }
        return suivante;
    }

    // Lance le jeu et affiche chaque étape
    void lancer() {
        for (int tour = 0; tour < maxIterations; tour++) {
            affichage->afficher(grille, tour);
            Grille suivante = calculerSuivante();
            if (suivante.estEgale(grille)) {
                std::cout << "Stable au tour " << tour << " : fin du jeu" << std::endl;
                return;
            }
            grille = suivante;
        }
    }

    // Avance de n tours sans rien afficher
     void avancer(int n) {
        for (int i = 0; i < n; i++) {
            grille = calculerSuivante();
        }
    }

    const Grille& getGrille() const { return grille; }
};

#endif