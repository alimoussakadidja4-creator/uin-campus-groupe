UIN-Campus

Système de gestion académique et de gestion des laboratoires et du parc informatique de l'Université Islamique du Niger.

Projet réalisé dans le cadre du cours de Programmation Orientée Objet en C++ moderne.

- Année universitaire : 2026-2027
- Langage : C++23
- Construction : CMake

Présentation

Le projet UIN-Campus est organisé autour d'un socle académique et de modules spécialisés.

Le socle permet notamment de gérer les étudiants, les enseignants, les promotions, les unités d'enseignement et les évaluations.

Le module Laboratoires et parc informatique permet de gérer :

- Les laboratoires et les postes informatiques.
- Les caractéristiques et les états des postes.
- Les logiciels installés.
- Les réservations de postes et de laboratoires.
- Les incidents et les interventions.
- La sauvegarde et le chargement des données CSV.

Architecture du projet

uin-campus-groupe/
├── include/uincampus/       # Interfaces publiques du socle
├── src/                     # Bibliothèque du socle UIN-Campus
├── modules/
│   └── parc/
│       ├── include/uincampus/  # Interfaces du module parc
│       ├── src/                # Implémentations du module
│       └── CMakeLists.txt
├── app/
│   ├── main.cpp               # Application principale UIN-Campus
│   ├── parc_main.cpp          # Application de gestion du parc
│   └── ...                    # Programmes de tests
├── docs/
│   ├── conception.md
│   ├── diagramme_classes.puml
│   └── diagramme_classes.png
├── data/                      # Données de l'application
└── CMakeLists.txt

Applications disponibles

1. UIN-Campus

Application principale de gestion académique.

2. UIN-Parc

Application dédiée à la gestion des laboratoires et du parc informatique.

Compilation

Depuis la racine du projet :

cmake -S . -B build
cmake --build build -j4

Exécution

Lancer l'application principale :

./build/app/uin-campus

Lancer l'application de gestion du parc :

./build/app/uin-parc

Tests automatisés

Le projet utilise CTest pour exécuter les tests automatisés.

Afficher les tests enregistrés :

ctest --test-dir build -N

Exécuter les tests :

ctest --test-dir build --output-on-failure

Le projet comporte huit tests automatisés.

Documentation

Le dossier "docs/" contient :

- "conception.md" : dossier de conception du projet.
- "diagramme_classes.puml" : source du diagramme UML.
- "diagramme_classes.png" : représentation graphique du diagramme.

Technologies utilisées

- C++23
- CMake
- Git et GitHub
- CSV pour la persistance des données

Équipe du projet

- Ali Moussa Kadidja
- Chaibou Garba Mounira
- Abdourahamane Meriem