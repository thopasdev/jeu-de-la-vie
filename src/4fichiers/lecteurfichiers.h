#ifndef LECTEURFICHIER_H
#define LECTEURFICHIER_H

#include <fstream>
#include <string>
#include <stdexcept>
#include "2grille/grille.h"

class LecteurFichier {
public:
    // Lit un fichier et renvoie la grille correspondante
    Grille lire(const std::string& chemin) const {
        std::ifstream fichier = ouvrir(chemin);       // 1. ouvrir le fichier
        Grille grille = lireTaille(fichier);          // 2. créer la grille vide
        lireCases(fichier, grille);                   // 3. faire vivre les cases à 1
        return grille;
    }

private:
    // 1. Ouvre fichier 
    std::ifstream ouvrir(const std::string& chemin) const {
        std::ifstream fichier(chemin);

        if (!fichier) {
            throw std::runtime_error("Impossible de prendre fichier " + chemin);
        }
        return fichier;
    }

    //Lit l c sur la première ligne et crée une grille morte
    Grille lireTaille(std::ifstream& fichier) const 
    {
        int lignes, colonnes;
        if (!(fichier >> lignes >> colonnes) || lignes <= 0 || colonnes <= 0) {
            throw std::runtime_error("Saisie lignes/colonnes");
        }
        return Grille(lignes, colonnes);
    }

    //Lit case
    void lireCases(std::ifstream& fichier, Grille& grille) const {
        for (int l = 0; l < grille.getLignes(); l++) {
            
            for (int c = 0; c < grille.getColonnes(); c++) {
                int valeur;
                if (!(fichier >> valeur) || (valeur != 0 && valeur != 1)) {
                    throw std::runtime_error("Valeur manquante ou differente de 0/1");
                }
                if (valeur == 1) {
                    grille.setEtat(l, c, &VIVANT);
                }
            }
        }
    }
};

#endif