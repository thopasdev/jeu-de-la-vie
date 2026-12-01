#include "Affichage.h"

#include <algorithm>
#include <stdexcept>

namespace {
const sf::Color COULEUR_VIVANTE(240, 240, 240);
const sf::Color COULEUR_MORTE(30, 30, 30);
}

Affichage::Affichage(std::size_t lignes, std::size_t colonnes,
                     unsigned tailleCellule, const std::string& titre)
    : m_lignes(lignes),
      m_colonnes(colonnes),
      m_taille(tailleCellule),
      m_titre(titre),
      m_fenetre(sf::VideoMode(static_cast<unsigned>(colonnes) * tailleCellule,
                              static_cast<unsigned>(lignes) * tailleCellule),
                titre, sf::Style::Titlebar | sf::Style::Close),
      m_sommets(sf::Quads, lignes * colonnes * 4) {
    m_fenetre.setFramerateLimit(60);

    // Marge de 1 px autour de chaque cellule : le fond sombre fait office de quadrillage.
    const float marge = (tailleCellule > 2) ? 1.f : 0.f;
    const float t = static_cast<float>(tailleCellule);

    for (std::size_t l = 0; l < m_lignes; ++l) {
        for (std::size_t c = 0; c < m_colonnes; ++c) {
            sf::Vertex* q = &m_sommets[(l * m_colonnes + c) * 4];
            const float x = static_cast<float>(c) * t;
            const float y = static_cast<float>(l) * t;
            q[0].position = {x + marge,     y + marge};
            q[1].position = {x + t - marge, y + marge};
            q[2].position = {x + t - marge, y + t - marge};
            q[3].position = {x + marge,     y + t - marge};
        }
    }
    mettreAJourTitre();
}

void Affichage::traiterEvenements() {
    sf::Event ev;
    while (m_fenetre.pollEvent(ev)) {
        if (ev.type == sf::Event::Closed) {
            m_fenetre.close();
        } else if (ev.type == sf::Event::KeyPressed) {
            switch (ev.key.code) {
                case sf::Keyboard::Escape: m_fenetre.close(); break;
                case sf::Keyboard::Space:  m_pause = !m_pause; break;
                case sf::Keyboard::Up:
                    m_delaiMs = std::max(DELAI_MIN, m_delaiMs - PAS_DELAI); break;
                case sf::Keyboard::Down:
                    m_delaiMs = std::min(DELAI_MAX, m_delaiMs + PAS_DELAI); break;
                default: break;
            }
            mettreAJourTitre();
        }
    }
}

bool Affichage::iterationDue() {
    if (m_pause) return false;
    if (m_horloge.getElapsedTime().asMilliseconds() >= m_delaiMs) {
        m_horloge.restart();
        return true;
    }
    return false;
}

void Affichage::afficher(const Matrice& matrice) {
    if (matrice.size() != m_lignes)
        throw std::invalid_argument("Affichage : nombre de lignes different de la fenetre");

    for (std::size_t l = 0; l < m_lignes; ++l) {
        if (matrice[l].size() != m_colonnes)
            throw std::invalid_argument("Affichage : nombre de colonnes different de la fenetre");
        for (std::size_t c = 0; c < m_colonnes; ++c) {
            const sf::Color couleur = matrice[l][c] ? COULEUR_VIVANTE : COULEUR_MORTE;
            sf::Vertex* q = &m_sommets[(l * m_colonnes + c) * 4];
            for (int i = 0; i < 4; ++i) q[i].color = couleur;
        }
    }

    m_fenetre.clear(sf::Color(60, 60, 60));
    m_fenetre.draw(m_sommets);
    m_fenetre.display();
}

void Affichage::mettreAJourTitre() {
    m_fenetre.setTitle(m_titre + " - " + std::to_string(m_delaiMs) + " ms" +
                       (m_pause ? " [PAUSE]" : ""));
}
