#ifndef AFFICHAGECONSOLE_H
#define AFFICHAGECONSOLE_H

#include <fstream>
#include <string>
#include <filesystem>
#include <iostream>
#include "5affichage/affichage.h"

// Mode console
class AffichageConsole : public Affichage {
private:
    std::string dossier;

public:
    // Construit nouveau dossier
    AffichageConsole(const std::string& cheminEntree) {
        dossier = std::filesystem::path(cheminEntree).stem().string() + "_out";
        std::filesystem::create_directories(dossier);
    }

    // Écrit la grille dans un fichier
    void afficher(const Grille& grille, int iteration) override {
        std::string nomFichier = dossier + "/iteration_" + std::to_string(iteration) + ".txt";
        std::ofstream fichier(nomFichier);

        // grille
        fichier << grille.getLignes() << " " << grille.getColonnes() << std::endl;
        for (int l = 0; l < grille.getLignes(); l++) {
            for (int c = 0; c < grille.getColonnes(); c++) {
                fichier << grille.estVivante(l, c) << " ";
            }
            fichier << std::endl;
        }

        std::cout << "Iteration " << iteration << " ecrite dans " << nomFichier << std::endl;
    }
};

#endif
