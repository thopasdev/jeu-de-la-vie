# Jeu de la vie (C++ orienté objet)

Implémentation en C++17 du jeu de la vie de John Conway, réalisée dans le cadre d'un projet de programmation orientée objet. Le programme lit une grille de départ dans un fichier, la fait évoluer selon les règles de Conway, puis la restitue soit dans des fichiers (mode console), soit dans une fenêtre SFML (mode graphique).

**Auteurs :** Ibrahim DJIDJI et [nom du binôme]

## Les règles du jeu

Chaque cellule est vivante ou morte et possède 8 voisines. À chaque itération :

- une cellule **morte** avec exactement **3** voisines vivantes devient vivante ;
- une cellule **vivante** avec **2 ou 3** voisines vivantes reste vivante, sinon elle meurt.

## Prérequis

- un compilateur C++ compatible **C++17** (g++) ;
- **make** ;
- **SFML 3.x** (modules `graphics`, `window`, `system`). Le code utilise l'API de SFML 3 : il ne compile pas avec SFML 2.

## Compilation

```bash
make          # compile le programme dans ./main
make test     # compile et lance les tests (./tests_bin)
make clean    # supprime les exécutables
```

## Utilisation

```bash
./main <fichier> <console|graphique> [tours] [torique]
```

| Argument | Rôle |
| --- | --- |
| `fichier` | chemin du fichier contenant la grille de départ |
| `console` ou `graphique` | mode de fonctionnement |
| `tours` | nombre maximal d'itérations (facultatif, 100 par défaut, entier > 0) |
| `torique` | active la grille torique : les bords sont reliés entre eux (facultatif) |

Exemples :

```bash
./main grilles/clignotant.txt console 10
./main grilles/clignotant.txt graphique 200 torique
```

Le programme s'arrête dès que l'**automate est stable** (la grille ne change plus), quand le **nombre de tours est atteint**, ou quand la **fenêtre est fermée** (mode graphique).

### Format du fichier d'entrée

La première ligne donne le nombre de lignes puis de colonnes. Elle est suivie de la matrice des cellules : `1` pour vivante, `0` pour morte.

```text
5 5
0 0 0 0 0
0 0 0 0 0
0 1 1 1 0
0 0 0 0 0
0 0 0 0 0
```

Un fichier absent, des dimensions invalides ou une valeur autre que 0 ou 1 provoquent un message d'erreur clair et un arrêt du programme avec le code 1.

### Mode console

À chaque itération, l'état de la grille est écrit dans un fichier, au même format que l'entrée, dans un dossier nommé `<nom_du_fichier_dentree>_out` créé à l'endroit où le programme est lancé. Par exemple, `grilles/clignotant.txt` produit :

```text
clignotant_out/iteration_0.txt
clignotant_out/iteration_1.txt
...
```

### Mode graphique

Une fenêtre SFML affiche la grille ; les cellules vivantes sont dessinées en blanc. La simulation démarre au lancement.

| Touche | Action |
| --- | --- |
| Flèche haut | itérations plus rapides |
| Flèche bas | itérations plus lentes |
| Espace | pause / reprise |

Une fois la simulation terminée, la fenêtre reste ouverte sur la dernière grille jusqu'à sa fermeture.

## Architecture

Le code est découpé en classes, chacune avec un seul rôle, et rangé par dossier dans `src/`.

| Dossier | Classes | Rôle |
| --- | --- | --- |
| `1etatcellule` | `EtatCellule` (abstraite), `EtatVivant`, `EtatMort` | État d'une cellule, par polymorphisme. Deux instances partagées : `VIVANT` et `MORT`. |
| `2grille` | `Cellule`, `Grille` | Une cellule pointe vers son état ; la grille contient les cellules, compte les voisines, gère le mode torique et compare deux grilles. |
| `3regle-parametres` | `Regle` (abstraite), `RegleConway` | Calcul du prochain état d'une cellule, dans une hiérarchie indépendante des états. |
| `4fichiers` | `LecteurFichier` | Lecture du fichier d'entrée et construction de la grille, avec contrôle des erreurs. |
| `5affichage` | `Affichage` (abstraite), `AffichageConsole`, `Affichagesfml` | Restitution de la grille : écriture de fichiers ou fenêtre SFML. |
| `6jeu` | `Jeu` | Chef d'orchestre : possède la grille, applique la règle, affiche, détecte la stabilité. |

Principes mis en œuvre :

- **Polymorphisme** pour les états, les règles et les affichages.
- **Séparation des responsabilités** : la partie visuelle est découplée de la logique du jeu. `Jeu` ne connaît l'affichage que par la classe abstraite `Affichage`.
- **Extensibilité** : ajouter une règle ou un type d'affichage revient à écrire une nouvelle classe fille, sans modifier `Jeu`.
- La grille suivante est calculée dans une **copie**, pour que le comptage des voisines ne soit pas faussé par les cellules déjà mises à jour.

## Tests

Le dossier `test/` contient un programme de test lancé par `make test`. Il vérifie notamment les états, la cellule, la grille (taille, voisines, comparaison), la règle de Conway, la lecture d'un fichier et, avec la fonction `testIterations(depart, attendue, n)`, l'état de la grille après un nombre arbitraire d'itérations (sans affichage, grâce à `Jeu::avancer`). Chaque ligne affiche `1` (vrai) ou `0` (faux).

Les tests se lancent depuis la racine du projet, car ils lisent `grilles/clignotant.txt`. Résultat attendu pour les tests d'itérations sur le clignotant :

```text
1 tour -> vertical : 1
2 tours -> pareil : 1
1 tour -> pareil : 0
```

## Arborescence

```text
.
├── Makefile
├── grilles/                 # grilles d'exemple (ex. clignotant.txt)
├── src/
│   ├── main.cpp
│   ├── 1etatcellule/
│   ├── 2grille/
│   ├── 3regle-parametres/
│   ├── 4fichiers/
│   ├── 5affichage/
│   └── 6jeu/
└── test/
```

## Conception

Le projet a été modélisé avec un diagramme de classes, un diagramme de séquence et un diagramme d'activité. [À compléter : emplacement des diagrammes, par exemple un dossier `docs/`.]

## Extensions (bonus)

- **Réalisé :** grille torique (option `torique`).
- **Non réalisé à ce jour :** cellules obstacles, placement de motifs pré-programmés au clavier, parallélisation du calcul. [À ajuster si l'un d'eux a été fait.]

## Problèmes rencontrés et solutions

| Problème | Solution |
| --- | --- |
| **SFML 2 contre SFML 3** : la première version de l'affichage graphique était écrite pour SFML 2 (`sf::Quads`, anciens événements, ancien `sf::VideoMode`) et ne compilait pas avec SFML 3 installé chez nous. | Réécriture de `Affichagesfml` avec l'API de SFML 3 (`pollEvent` renvoyant un `optional`, `getIf`, `sf::Keyboard::Key`, `VideoMode` avec un `Vector2u`). La version requise est maintenant indiquée dans les prérequis. |
| **Assemblage des modules écrits séparément** : des noms de fichiers et des `#include` ne correspondaient pas (casse des noms, fichier d'en-tête absent du dépôt), ce qui bloquait la compilation sous Linux, qui distingue les majuscules. | Convention commune : noms de fichiers en minuscules, `#include` écrits depuis `src/` (par exemple `"2grille/grille.h"`), option `-Isrc` dans le `Makefile`. |
| **Conflits Git** à la fusion des branches quand nous modifiions les mêmes fichiers. | Résolution des conflits à la main, puis commits plus fréquents et plus petits, avec un fichier modifié par un seul membre à la fois quand c'était possible. |
| **Fichiers générés dans le dépôt** : exécutables, fichiers objets et dossiers `_out` risquaient d'être versionnés. | Mise à jour du `.gitignore` et vérification de ce que Git suit réellement avec `git ls-files`. |
| **Tester le jeu sans interface graphique** : l'énoncé demande de vérifier la grille après *n* itérations, alors que `Jeu` pilote un affichage. | `Jeu::avancer(n)` fait avancer la grille sans affichage, et le constructeur accepte `nullptr` à la place de l'affichage. `Grille::estEgale` compare ensuite le résultat à la grille attendue. |
| **Mise à jour simultanée des cellules** : modifier la grille en place fausse le comptage des voisines des cellules suivantes. | `Jeu::calculerSuivante` calcule la génération suivante dans une copie de la grille, qui remplace l'ancienne une fois toutes les cellules traitées. |

## Améliorations possibles

**Qualité du code**

- Gérer l'affichage dans `main.cpp` avec un `std::unique_ptr<Affichage>` au lieu de `new` / `delete`, pour éviter une fuite mémoire si une exception est levée.
- Ajouter dans `Grille` une méthode qui renvoie l'état d'une cellule : `Jeu` reconstruit aujourd'hui l'état à partir d'un booléen, ce qui empêcherait d'ajouter proprement un état « obstacle ».
- Uniformiser les noms (`Affichagesfml` en `AffichageSFML`, `estdansGrille` en `estDansGrille`).
- Séparer les déclarations (`.h`) des définitions (`.cpp`) pour les classes les plus longues.
- Remplacer les tests affichés en `1` et `0` par un cadre de test (par exemple `assert` ou Catch2) qui signale clairement les échecs.

**Robustesse**

- Vérifier que le fichier de sortie s'est bien ouvert dans `AffichageConsole`.
- Retirer l'espace en fin de ligne dans les fichiers écrits en mode console, pour respecter strictement le format d'entrée.
- Borner le délai maximal entre deux itérations dans le mode graphique.

**Performance**

- Dessiner la grille avec un `sf::VertexArray` mis à jour une fois par itération, au lieu d'un appel de dessin par cellule vivante.
- Paralléliser le calcul de la génération suivante (extension demandée par l'énoncé).

**Fonctionnalités**

- Ajouter un état « obstacle » à la hiérarchie `EtatCellule`, sans modifier le fonctionnement de base.
- Permettre de placer des motifs pré-programmés (planeur, clignotant, etc.) avec le clavier pendant la simulation.
- Ajouter d'autres règles en créant de nouvelles classes filles de `Regle`.
