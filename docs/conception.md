# DOSSIER DE CONCEPTION
## Projet : Gestion des laboratoires et du parc informatique

**Université :** Université Islamique du Niger
**Module :** Programmation Orientée Objet en C++ moderne
**Langage :** C++23
**Sujet :** Sujet 9 — Laboratoires et parc informatique
**Année universitaire :** 2026-2027

---

# 1. Présentation du sujet et périmètre retenu

## 1.1 Présentation

Le projet consiste à développer un système de gestion des laboratoires et du parc informatique de l'Université Islamique du Niger.

L'application permet de gérer les laboratoires, les postes informatiques, les réservations et les incidents liés aux équipements.

Elle prend également en compte le contexte académique de l'université, notamment les étudiants, les promotions, les unités d'enseignement et les enseignants.

## 1.2 Objectifs

Les principaux objectifs sont :

- Gérer les laboratoires informatiques.
- Enregistrer les postes informatiques et leurs caractéristiques.
- Suivre l'état des postes.
- Gérer les logiciels installés sur les postes.
- Réserver un poste informatique pour un étudiant.
- Réserver un laboratoire pour une séance pédagogique.
- Éviter les conflits de réservation.
- Définir un quota hebdomadaire de réservation.
- Déclarer et suivre les incidents informatiques.
- Enregistrer les données dans des fichiers CSV.

## 1.3 Périmètre fonctionnel

Le projet couvre principalement trois domaines :

1. La gestion des laboratoires et des postes.
2. La gestion des réservations.
3. La gestion des incidents et la persistance des données.

Le module utilise certaines classes du socle UIN-Campus pour prendre en compte le contexte académique.

Le socle fonctionnel retenu s'appuie sur cinq exigences principales :

- LAB-01 : gestion des laboratoires, des postes, de leurs caractéristiques, des logiciels installés et de leur état ;
- LAB-02 : réservation des laboratoires pour les séances de TP et des postes pour les étudiants, sans conflit ;
- LAB-03 : signalement et suivi des incidents informatiques ;
- LAB-04 : vérification des logiciels requis par une unité d'enseignement lors d'une réservation de laboratoire ;
- LAB-05 : application de quotas hebdomadaires de réservation par étudiant.

Les fonctionnalités avancées, telles que les notifications automatiques et la maintenance préventive, ne sont pas présentées comme des fonctionnalités déjà réalisées.

---

# 2. Cas d'utilisation principaux

## 2.1 Acteurs

Les principaux acteurs du système sont :

- **Administrateur :** gère les laboratoires, les postes et les logiciels.
- **Étudiant :** peut effectuer une réservation de poste informatique.
- **Enseignant :** intervient dans le cadre des réservations de laboratoire pour les séances pédagogiques.
- **Responsable informatique :** suit les incidents et les interventions.

## 2.2 Scénarios principaux

### Scénario 1 : Ajouter un laboratoire

1. L'administrateur accède à la gestion des laboratoires.
2. Il saisit l'identifiant, le nom et la localisation.
3. Le système crée le laboratoire.
4. Le laboratoire est ajouté au parc informatique.

### Scénario 2 : Réserver un poste

1. L'étudiant fournit son matricule.
2. Il indique le poste souhaité.
3. Il choisit une date et un créneau horaire.
4. Le système vérifie la disponibilité du poste.
5. Le système vérifie les règles de réservation et le quota.
6. Si les conditions sont respectées, la réservation est enregistrée.

### Scénario 3 : Réserver un laboratoire

1. L'utilisateur indique le laboratoire souhaité.
2. Il fournit le code de l'unité d'enseignement.
3. Il indique l'enseignant responsable.
4. Il choisit la date et le créneau.
5. Le système vérifie la disponibilité du laboratoire.
6. Si les conditions sont respectées, la réservation est enregistrée.

### Scénario 4 : Déclarer un incident

1. Le responsable informatique sélectionne un poste.
2. Il décrit le problème rencontré.
3. Le système enregistre l'incident avec l'état « Signalé ».
4. Le responsable peut commencer le traitement.
5. Il peut enregistrer des interventions.
6. Il peut finalement marquer l'incident comme résolu.

---

# 3. Diagramme de classes UML

Le diagramme de classes présente l'organisation des principales classes du module Laboratoires et parc informatique ainsi que leurs relations avec le socle UIN-Campus.

Il représente notamment les classes Poste, Laboratoire, ParcInformatique, Reservation, Incident, GestionIncidents et DepotCsv.

Le diagramme source est disponible dans :

`docs/diagramme_classes.puml`

L'image du diagramme est disponible dans :

`docs/diagramme_classes.png`

![Diagramme de classes UML](diagramme_classes.png)

---

# 4. Responsabilités et invariants des classes principales

## 4.1 Classe Poste

**Responsabilité :** représenter un poste informatique.

Elle contient son identifiant, sa marque, son modèle, son état et la liste des logiciels installés.

**Invariant :** un poste possède un identifiant et un état parmi les états définis par l'énumération EtatPoste.

**Type :** entité.

## 4.2 Classe Laboratoire

**Responsabilité :** représenter un laboratoire informatique et gérer les postes qu'il contient.

Elle permet d'ajouter un poste, de rechercher un poste et de vérifier les logiciels requis.

**Invariant :** un laboratoire possède un identifiant, un nom et une localisation.

**Type :** entité.

## 4.3 Classe creneau

**Responsabilité :** représenter une période de réservation.

Elle contient une date, une heure de début et une heure de fin.

**Invariant :** la date et les heures doivent respecter le format attendu et le créneau doit être cohérent.

**Type :** objet valeur.

## 4.4 Classe Reservation

**Responsabilité :** représenter une réservation de manière générale.

Elle contient un identifiant, un créneau et un état indiquant si la réservation est active.

**Invariant :** une réservation possède un identifiant et un créneau.

**Type :** entité abstraite.

## 4.5 Classe ReservationPoste

**Responsabilité :** représenter la réservation d'un poste informatique par un étudiant.

Elle hérite de la classe Reservation.

**Invariant :** elle contient l'identifiant du poste et celui de l'étudiant.

**Type :** entité.

## 4.6 Classe ReservationLaboratoire

**Responsabilité :** représenter la réservation d'un laboratoire pour une unité d'enseignement.

Elle hérite de la classe Reservation.

**Invariant :** elle contient l'identifiant du laboratoire, le code de l'UE et l'identifiant de l'enseignant.

**Type :** entité.

## 4.7 Classe ParcInformatique

**Responsabilité :** gérer l'ensemble des laboratoires et des réservations.

Elle permet notamment d'ajouter un laboratoire, de réserver un poste ou un laboratoire et de définir un quota hebdomadaire.

Elle conserve également des références vers les informations académiques nécessaires.

**Invariant :** les réservations et les laboratoires sont gérés par le parc informatique.

**Type :** service de domaine.

## 4.8 Classe Incident

**Responsabilité :** représenter un incident lié à un poste informatique.

Elle conserve sa description, sa date de signalement, son état et son historique d'interventions.

**Invariant :** un incident possède un identifiant, un poste concerné et un état défini.

**Type :** entité.

## 4.9 Classe GestionIncidents

**Responsabilité :** gérer les incidents du parc informatique.

Elle permet de déclarer un incident, de commencer son traitement, d'enregistrer une intervention et de le résoudre.

**Invariant :** elle utilise une référence vers le parc informatique.

**Type :** service de domaine.

## 4.10 Classe DepotCsv

**Responsabilité :** assurer la sauvegarde et le chargement des données à partir de fichiers CSV.

Elle prend en charge les laboratoires, les réservations et les incidents.

**Invariant :** les opérations de lecture et d'écriture doivent respecter la structure des fichiers CSV utilisés.

**Type :** service technique.

# 4.11 Structure Intervention

Responsabilité : représenter une intervention effectuée dans le cadre du traitement d'un incident.

Elle contient le nom du responsable, une description de l'intervention et sa date.

Type : structure de données associée à l'entité Incident.

# 4.12 Énumérations des états

Le projet utilise deux énumérations pour représenter les états possibles.

EtatPoste :

- Disponible
- Occupe
- EnPanne
- EnMaintenance

EtatIncident :

- Signale
- EnCours
- Resolu

Ces énumérations limitent les valeurs possibles et facilitent la gestion des états du système.

---

# 5. Choix de représentation des relations et de la propriété

Le projet utilise plusieurs types de relations entre les classes.

## 5.1 Composition

Un laboratoire contient plusieurs postes informatiques.

La classe Laboratoire possède un attribut de type :

`std::vector<Poste>`

Cela signifie que les postes sont stockés directement dans le laboratoire.

La classe Incident contient également un historique d'interventions.

## 5.2 Héritage

La classe Reservation est une classe abstraite.

Deux classes spécialisées en héritent :

- ReservationPoste.
- ReservationLaboratoire.

Cette organisation permet de regrouper les propriétés communes des réservations.

## 5.3 Association

La classe GestionIncidents utilise le parc informatique à travers une référence.

La classe ParcInformatique conserve également des références non propriétaires vers Promotion, UE et Enseignant.

## 5.4 Gestion des réservations

Le parc informatique conserve les réservations sous la forme :

`std::vector<std::shared_ptr<Reservation>>`

Ce choix permet de stocker différents types de réservations dans une même collection.

# 5.5 Propriété et durée de vie des objets

La propriété des objets est représentée selon leur rôle dans le système.

- "Laboratoire" possède directement ses postes à travers un "std::vector<Poste>".
- "Incident" possède son historique d'interventions à travers un "std::vector<Intervention>".
- "ParcInformatique" conserve ses laboratoires dans un "std::vector<Laboratoire>".
- "GestionIncidents" conserve les incidents dans un "std::vector<Incident>".
- "Reservation" possède son créneau par valeur.

Pour les réservations, "ParcInformatique" utilise un "std::vector<std::shared_ptr<Reservation>>". Ce choix permet de conserver des objets issus de plusieurs classes dérivées dans une même collection polymorphe.

La classe "GestionIncidents" utilise une référence vers "ParcInformatique". Elle ne possède donc pas le parc.

De même, les pointeurs vers "Promotion", "UE" et "Enseignant" conservés par "ParcInformatique" sont non propriétaires. Les objets correspondants doivent rester valides pendant leur utilisation.

---

# 6. Choix de conception avancés

# 6.1. Héritage et polymorphisme

Le projet utilise l'héritage pour représenter des éléments ayant un comportement commun.

Dans le module de gestion du parc informatique, la classe "Reservation" est une classe abstraite. Elle possède une méthode virtuelle pure "getType()", qui est redéfinie dans ses deux classes dérivées :

- "ReservationPoste" : représente une réservation de poste informatique.
- "ReservationLaboratoire" : représente une réservation de laboratoire.

Ce choix permet de manipuler les différents types de réservations à travers une interface commune.

Le socle UIN-Campus utilise également l'héritage avec la classe abstraite "Personne", dont dérivent notamment "Etudiant" et "Enseignant".

# 6.2. Choix entre héritage et std::variant

Pour représenter les différents types de réservations, deux approches étaient possibles : l'héritage et "std::variant".

Le projet a retenu l'héritage. La classe abstraite "Reservation" définit les éléments communs aux réservations, tandis que les classes dérivées apportent leurs propres informations.

Cette solution permet d'utiliser le polymorphisme et facilite l'ajout de nouveaux types de réservations sans modifier la structure générale du parc informatique.

Le projet n'utilise pas "std::variant" ni "std::visit".

# 6.3. Composants génériques de la bibliothèque standard

Le projet s'appuie sur plusieurs composants génériques de la bibliothèque standard C++ :

- "std::vector" : pour stocker les postes, les laboratoires, les incidents et les réservations.
- "std::shared_ptr<Reservation>" : pour stocker et manipuler les différents types de réservations à travers leur classe de base.
- "std::unique_ptr<ModeEvaluation>" : utilisé dans le socle pour gérer les copies polymorphiques des modes d'évaluation.
- "std::span" : utilisé dans le socle pour transmettre des séquences de notes sans effectuer de copie.

Le projet ne définit pas de conteneur générique personnalisé. Il privilégie les composants de la bibliothèque standard.

# 6.4. Gestion de la propriété et de la durée de vie

Les réservations sont stockées dans un "std::vector<std::shared_ptr<Reservation>>" au sein de "ParcInformatique". Cela permet de conserver différents types de réservations dans une même collection grâce au polymorphisme.

Dans le socle, les modes d'évaluation utilisent "std::unique_ptr<ModeEvaluation>" pour gérer leur propriété exclusive et leur clonage.

Ces choix permettent d'adapter la gestion des objets à leur utilisation dans le projet.

# 6.5. Patrons et principes de conception

Le projet applique principalement les principes suivants :

- Séparation des responsabilités : chaque classe possède un rôle précis. Par exemple, "ParcInformatique" gère les laboratoires et les réservations, tandis que "GestionIncidents" prend en charge les incidents.
- Polymorphisme : les classes dérivées de "Reservation" partagent une interface commune.
- Centralisation de la persistance : "DepotCsv" regroupe les opérations de lecture et d'écriture des données CSV.

Ces choix rendent le code plus organisé, réutilisable et plus facile à maintenir.
---

# 7. Persistance des données

Le projet utilise des fichiers CSV pour sauvegarder les informations.

Les principaux fichiers sont :

- `data/laboratoires.csv`
- `data/reservations.csv`
- `data/incidents.csv`
- `data/quota.txt`

# 7.1 Exemple de représentation des données au format JSON

Même si l'application utilise actuellement des fichiers CSV pour la persistance, le format JSON permet d'illustrer une représentation structurée des données du domaine.

Voici un exemple illustratif d'un laboratoire et de ses postes informatiques :


```json
{
    Commentaires sur la structure :

- "laboratoire" représente un laboratoire informatique.
- "id" correspond à l'identifiant unique du laboratoire.
- "nom" et "localisation" décrivent le laboratoire.
- "postes" est une liste des postes informatiques appartenant au laboratoire.
- Chaque poste possède un identifiant, une marque, un modèle et un état.
- "logiciels" contient la liste des logiciels installés sur chaque poste.
- La valeur de "etat" correspond à l'une des valeurs définies dans l'énumération "EtatPoste".

Cet exemple est illustratif. Il montre comment les données peuvent être organisées sous forme d'objets imbriqués. Il ne représente pas le format réellement utilisé par l'application, qui repose sur des fichiers CSV.
}
```

{
  "laboratoire": {
    "id": "LAB-001",
    "nom": "Laboratoire Informatique",
    "localisation": "Bloc A",
    "postes": [
      {
        "id": "POSTE-001",
        "marque": "HP",
        "modele": "EliteBook",
        "etat": "Disponible",
        "logiciels": [
          "Visual Studio Code",
          "Code::Blocks"
        ]
      },
      {
        "id": "POSTE-002",
        "marque": "Dell",
        "modele": "Latitude",
        "etat": "EnMaintenance",
        "logiciels": [
          "Visual Studio Code"
        ]
      }
    ]
  }
}

La classe DepotCsv centralise les opérations de sauvegarde et de chargement.

Cette organisation permet de conserver les données entre plusieurs exécutions de l'application.

# 8. Stratégie de tests

Les tests permettent de vérifier le bon fonctionnement des différentes fonctionnalités du système de gestion des laboratoires et du parc informatique.

Le projet utilise des programmes de tests écrits en C++, ainsi que CTest pour exécuter automatiquement les tests enregistrés dans la configuration CMake.

# 8.1 Tests présents dans le projet

Le projet contient huit fichiers sources de tests :

Fichier de test| Éléments vérifiés
"test_poste.cpp"| Gestion des postes informatiques et de leurs états.
"test_creneau.cpp"| Vérification des créneaux horaires.
"test_laboratoire.cpp"| Création des laboratoires, ajout et recherche des postes.
"test_parc_informatique.cpp"| Gestion du parc, disponibilité et réservations.
"test_incidents.cpp"| Déclaration et suivi des incidents.
"test_depot_csv.cpp"| Sauvegarde et chargement des laboratoires.
"test_reservations_csv.cpp"| Sauvegarde et restauration des réservations.
"test_incidents_csv.cpp"| Sauvegarde et restauration des incidents.

Parmi ces huit fichiers, six tests sont actuellement enregistrés dans CTest. Les tests concernant les postes et les créneaux ne sont pas encore enregistrés dans CTest.

# 8.2 Exécution des tests

Pour afficher les tests enregistrés dans CTest, la commande suivante est utilisée :

"ctest --test-dir build -N"

Pour exécuter les tests enregistrés et afficher les éventuelles erreurs, on utilise :

"ctest --test-dir build --output-on-failure"

# 8.3 Résultats attendus

Chaque test doit se terminer sans erreur.

Les tests permettent notamment de vérifier :

- La cohérence des données enregistrées.
- Le respect des règles de réservation.
- La gestion des états des postes informatiques.
- Le suivi du cycle de vie des incidents.
- La fiabilité de la sauvegarde et de la restauration des données CSV.
- La validité des créneaux horaires.

L'objectif est de détecter les erreurs et de s'assurer que les principales fonctionnalités du système fonctionnent correctement.

# 8.4 Résultat de l'exécution

L'exécution des tests avec la commande "ctest --test-dir build --output-on-failure" s'est terminée avec succès.

Les six tests enregistrés dans CTest ont été exécutés sans erreur. Ce résultat confirme le bon fonctionnement des fonctionnalités couvertes par ces tests.
---

# 9. Planning et répartition des rôles

Le projet a été réalisé en équipe de trois membres :

- Ali Moussa Kadidja
- Chaibou Garba Mounira
- Abdourahamane Meriem

Afin de faciliter le développement et l'intégration du système, le travail a été réparti en trois grandes parties.

9.1 Répartition des responsabilités

Partie A — Données de base

Responsable : Ali Moussa Kadidja

Responsabilités :

- Création et gestion des postes informatiques.
- Création et gestion des laboratoires.
- Gestion des créneaux horaires.
- Définition des états des postes et des exceptions associées.

Partie B — Règles métier

Responsable : Chaibou Garba Mounira

Responsabilités :

- Gestion des réservations de postes et de laboratoires.
- Vérification des disponibilités et des conflits.
- Application des quotas de réservation.
- Gestion des incidents informatiques.

Partie C — Persistance et application

Responsable : Abdourahamane Meriem

Responsabilités :

- Gestion de la sauvegarde et du chargement des données CSV.
- Intégration des différentes parties.
- Développement de l'application principale et de son menu.
- Vérification du fonctionnement global du système.

9.2 Intégration et validation

Après le développement des différentes parties, les composants ont été intégrés dans le projet principal.

Des tests ont ensuite été exécutés avec CTest afin de vérifier le fonctionnement des fonctionnalités développées.

Cette organisation a permis de répartir le travail, de faciliter la collaboration et de réunir les différentes fonctionnalités dans une application commune.

---

# Conclusion

Ce projet permet de mettre en pratique les notions de programmation orientée objet en C++ moderne.

Il repose sur une organisation en classes avec des responsabilités distinctes, l'utilisation de l'héritage, des associations, des compositions et de la persistance des données.

Le système constitue une base de gestion des laboratoires et du parc informatique de l'Université Islamique du Niger.
