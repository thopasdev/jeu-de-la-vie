#pragma once
#include <cstddef>
#include <filesystem>
#include <string>

#include "Matrice.h"

// Responsabilité unique : lecture de l'état initial et écriture des itérations.
class Fichier {
public:
    explicit Fichier(const std::string& cheminEntree);

    // Lit le fichier d'entrée. Lève std::runtime_error si le fichier est
    // absent ou mal formé (taille invalide, valeur différente de 0/1, données manquantes).
    Matrice lire() const;

    // Écrit l'état d'une itération dans <nom_entree>_out/iteration_<n>.txt
    // (le dossier est créé si nécessaire).
    void ecrireIteration(const Matrice& matrice, std::size_t iteration) const;

    const std::filesystem::path& dossierSortie() const { return m_sortie; }

private:
    static void ecrire(const Matrice& matrice, const std::filesystem::path& chemin);

    std::filesystem::path m_entree;
    std::filesystem::path m_sortie;
};
