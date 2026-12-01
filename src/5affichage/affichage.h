#pragma once
#include <SFML/Graphics.hpp>
#include <cstddef>
#include <string>

#include "Matrice.h"

// Responsabilité unique : interface graphique (SFML 2.x).
// Ne connait rien de la logique du jeu : elle affiche une Matrice et
// indique quand une nouvelle itération doit etre calculee.
//
// Commandes : Espace = pause/reprise, Haut = plus rapide, Bas = plus lent,
//             Echap = quitter.
class Affichage {
public:
    Affichage(std::size_t lignes, std::size_t colonnes,
              unsigned tailleCellule = 20,
              const std::string& titre = "Jeu de la vie");

    bool estOuverte() const { return m_fenetre.isOpen(); }

    // Traite les evenements (fermeture, clavier).
    void traiterEvenements();

    // Vrai si la simulation n'est pas en pause et que le delai entre deux
    // iterations est ecoule (remet alors le chronometre a zero).
    bool iterationDue();

    // Dessine l'etat courant. Lève std::invalid_argument si les dimensions different.
    void afficher(const Matrice& matrice);

    int delaiMs() const { return m_delaiMs; }
    bool enPause() const { return m_pause; }

private:
    void mettreAJourTitre();

    std::size_t m_lignes;
    std::size_t m_colonnes;
    unsigned m_taille;
    std::string m_titre;

    sf::RenderWindow m_fenetre;
    sf::VertexArray m_sommets;   // positions calculees une seule fois
    sf::Clock m_horloge;

    int m_delaiMs = 200;
    bool m_pause = false;

    static constexpr int DELAI_MIN = 10;
    static constexpr int DELAI_MAX = 2000;
    static constexpr int PAS_DELAI = 50;
};
