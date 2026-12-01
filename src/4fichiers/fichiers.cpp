#include "Fichier.h"

#include <fstream>
#include <stdexcept>

namespace fs = std::filesystem;

Fichier::Fichier(const std::string& cheminEntree)
    : m_entree(cheminEntree),
      m_sortie(m_entree.stem().string() + "_out") {}

Matrice Fichier::lire() const {
    std::ifstream in(m_entree);
    if (!in)
        throw std::runtime_error("Impossible d'ouvrir le fichier : " + m_entree.string());

    long lignes = 0, colonnes = 0;
    if (!(in >> lignes >> colonnes) || lignes <= 0 || colonnes <= 0)
        throw std::runtime_error("Premiere ligne invalide : attendu '<lignes> <colonnes>' (entiers > 0)");

    Matrice matrice(static_cast<std::size_t>(lignes),
                    std::vector<bool>(static_cast<std::size_t>(colonnes), false));

    for (auto& ligne : matrice) {
        for (std::size_t c = 0; c < ligne.size(); ++c) {
            int valeur = -1;
            if (!(in >> valeur))
                throw std::runtime_error("Donnees insuffisantes ou illisibles dans la matrice");
            if (valeur != 0 && valeur != 1)
                throw std::runtime_error("Valeur invalide dans la matrice (seuls 0 et 1 sont acceptes)");
            ligne[c] = (valeur == 1);
        }
    }
    return matrice;
}

void Fichier::ecrireIteration(const Matrice& matrice, std::size_t iteration) const {
    fs::create_directories(m_sortie);
    ecrire(matrice, m_sortie / ("iteration_" + std::to_string(iteration) + ".txt"));
}

void Fichier::ecrire(const Matrice& matrice, const fs::path& chemin) {
    std::ofstream out(chemin);
    if (!out)
        throw std::runtime_error("Impossible d'ecrire le fichier : " + chemin.string());

    const std::size_t lignes = matrice.size();
    const std::size_t colonnes = lignes ? matrice.front().size() : 0;
    out << lignes << ' ' << colonnes << '\n';

    for (const auto& ligne : matrice) {
        for (std::size_t c = 0; c < ligne.size(); ++c) {
            if (c) out << ' ';
            out << (ligne[c] ? 1 : 0);
        }
        out << '\n';
    }
}
