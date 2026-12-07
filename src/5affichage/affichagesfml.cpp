#include "5affichage/affichagesfml.h"

//fenetre taille grille
Affichagesfml::Affichagesfml(int lignes, int colonnes, int taille): 
    fenetre(sf::VideoMode(sf::Vector2u(colonnes * taille, lignes * taille)), "Jeu de la vie"),
    tailleCase(taille),
    delaiMs(200) {
    fenetre.setPosition(sf::Vector2i(100, 100));
}


//fermeture + fleches pour la vitesse
void Affichagesfml::gererEvenements() {
    while (const std::optional event = fenetre.pollEvent()) {
        if (event->is<sf::Event::Closed>()) fenetre.close();

        if (const sf::Event::KeyPressed* touche = event->getIf<sf::Event::KeyPressed>()) {
            if (touche->code == sf::Keyboard::Key::Up && delaiMs > 50) delaiMs -= 50;
            if (touche->code == sf::Keyboard::Key::Down) delaiMs += 50;
            if (touche->code == sf::Keyboard::Key::Space) enPause = !enPause;
        }
    }
}

//dessine les cases vivantes
void Affichagesfml::dessiner(const Grille& grille) {
    fenetre.clear(sf::Color::Black);
    sf::RectangleShape carre(sf::Vector2f(tailleCase - 1.f, tailleCase - 1.f));
    for (int l = 0; l < grille.getLignes(); l++) {
        for (int c = 0; c < grille.getColonnes(); c++) {
            if (grille.estVivante(l, c)) {
                carre.setPosition(sf::Vector2f(c * tailleCase, l * tailleCase));
                fenetre.draw(carre);
            }
        }
    }
    fenetre.display();
}

//evenements + titre + (pause) + dessin + attente
void Affichagesfml::afficher(const Grille& grille, int iteration) {
    gererEvenements();
    derniere = &grille;
    fenetre.setTitle("Jeu de la vie Tour " + std::to_string(iteration));

    //ajout pause : tant que pause, on reste sur ce tour
    while (enPause && fenetre.isOpen()) {
        gererEvenements();               //pour pouvoir reprendre ou fermer
        dessiner(grille);
        sf::sleep(sf::milliseconds(50));
    }

    if (!fenetre.isOpen()) return;       //croix cliquee : on ne dessine plus
    dessiner(grille);
    sf::sleep(sf::milliseconds(delaiMs));
}
//fenetre ouverte ?
bool Affichagesfml::estOuvert() const {
    return fenetre.isOpen();
}

//fin du jeu : on redessine la derniere grille jusqu'a la croix
void Affichagesfml::terminer() {
    while (fenetre.isOpen()) {
        gererEvenements();
        if (derniere != nullptr && fenetre.isOpen()) dessiner(*derniere);
        sf::sleep(sf::milliseconds(50));
    }
}