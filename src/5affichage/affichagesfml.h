#ifndef AFFICHAGEsfml_H
#define AFFICHAGEsfml_H

#include <SFML/Graphics.hpp>
#include "5affichage/affichage.h"

// Touches : Haut = plus rapide,
//  Bas = plus lent et Espace =pause 

class Affichagesfml : public Affichage {
private:
    sf::RenderWindow fenetre;
    int tailleCase;      // taille d'une case en pixels
    int delaiMs;         // pause entre deux tours (vitesse)
   
    void gererEvenements();
    const Grille* derniere = nullptr;    //derniere grille affichee (pour la fin)
    bool enPause = false; 
    void dessiner(const Grille& grille); //dessine une grille;

public:
    Affichagesfml(int lignes, int colonnes, int tailleCase);

    void afficher(const Grille& grille, int iteration) override;
    bool estOuvert() const override;
    void terminer() override;
};

#endif