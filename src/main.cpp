#include <iostream>
#include <string>
#include <stdexcept>
#include <algorithm>
#include "4fichiers/lecteurfichiers.h"
#include "5affichage/affichageconsole.h"
#include "5affichage/affichagesfml.h"
#include "6jeu/jeu.h"

int main(int argc, char* argv[]) {
    //verif parametres
    if (argc < 3) {
        std::cout << "Utilisation : ./main <fichier> <console/graphique> [tours] [torique]" << std::endl;   //ajout torique
        return 1;
    }

    std::string chemin = argv[1];
    std::string mode = argv[2];

    try {
        int tours = 100;
        if (argc >= 4) {
            tours = std::stoi(argv[3]);
            if (tours <= 0) throw std::runtime_error("Le nombre de tours doit etre > 0");
        }

        //lecture fichier
        LecteurFichier lecteur;
        Grille grille = lecteur.lire(chemin);
        if (argc >= 5 && std::string(argv[4]) == "torique") grille.setTorique(true);   //ajout torique

        //choix affichage
        Affichage* affichage = nullptr;
        if (mode == "console") {
            affichage = new AffichageConsole(chemin);
        } else if (mode == "graphique") {
            int taille = 800 / std::max(grille.getLignes(), grille.getColonnes());
            if (taille < 1) taille = 1;
            affichage = new Affichagesfml(grille.getLignes(), grille.getColonnes(), taille);
        } else {
            throw std::runtime_error("Mode inconnu : " + mode);
        }

        //lancement du jeu
        RegleConway conway;
        Jeu jeu(grille, &conway, affichage, tours);
        jeu.lancer();

        delete affichage;
    } catch (const std::exception& e) {
        std::cout << "Erreur : " << e.what() << std::endl;
        return 1;
    }
    return 0;
}