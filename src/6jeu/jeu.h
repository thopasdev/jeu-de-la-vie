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
    Affichage* affichage;
    int maxIterations;

public:
    Jeu(const Grille& g, const Regle* r, Affichage* a, int max)
        : grille(g), regle(r), affichage(a), maxIterations(max) {}

private:
    //prend une case (l,c) : &VIVANT ou &MORT
    const EtatCellule* etatDe(int l, int c) const {
        if (grille.estVivante(l, c)) return &VIVANT;
        return &MORT;
    }

    //grille compte, regle decide
    const EtatCellule* calculerCase(int l, int c) const {
        int n = grille.compterVoisines(l, c);
        return regle->prochainEtat(etatDe(l, c), n);
    }

public:
    //Tour suivant grille suivante dans un brouillon (sans toucher l'actuelle)
    Grille calculerSuivante() const {
        Grille suivante(grille.getLignes(), grille.getColonnes());
        for (int l = 0; l < grille.getLignes(); l++) {
            for (int c = 0; c < grille.getColonnes(); c++) {
                suivante.setEtat(l, c, calculerCase(l, c));
            }
        }
        return suivante;
    }

private:
    //Fin de tour
    bool jouerUnTour(int tour) {
        affichage->afficher(grille, tour);
        Grille suivante = calculerSuivante();
        if (suivante.estEgale(grille)) {
            std::cout << "Stable au tour " << tour << " : fin du jeu" << std::endl;
            return false;
        }
        grille = suivante;
        return true;
    }

public:
    //jusq'au tour max 
    void lancer() {
        for (int tour = 0; tour < maxIterations; tour++) {
            if (!affichage->estOuvert()) break;
            if (!jouerUnTour(tour)) break;
        }
        affichage->terminer();
    }
    //n tours sans affichage
    void avancer(int n) {
        for (int i = 0; i < n; i++) {
            grille = calculerSuivante();
        }
    }

    const Grille& getGrille() const { return grille; }
};

#endif