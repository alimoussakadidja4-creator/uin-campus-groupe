#include "uincampus/parc_informatique.hpp"
#include "uincampus/gestion_incidents.hpp"
#include "uincampus/reservation_poste.hpp"
#include "uincampus/reservation_laboratoire.hpp"
#include "uincampus/depot_csv.hpp"
#include "uincampus/promotion.hpp"
#include "uincampus/etudiant.hpp"
#include "uincampus/enseignant.hpp"
#include "uincampus/ue.hpp"
#include "uincampus/matricule.hpp"


#include <iostream>
#include <limits>
#include <string>
#include <exception>
#include <filesystem>
#include <utility>
#include <fstream>

namespace {

const std::string DOSSIER_DONNEES = "data";

const std::string FICHIER_LABORATOIRES =
DOSSIER_DONNEES + "/laboratoires.csv";

const std::string FICHIER_RESERVATIONS =
DOSSIER_DONNEES + "/reservations.csv";

const std::string FICHIER_INCIDENTS =
DOSSIER_DONNEES + "/incidents.csv";


const std::string FICHIER_QUOTA =
DOSSIER_DONNEES + "/quota.txt";

// Sauvegarde du quota hebdomadaire.
void sauvegarderQuota(const uin::ParcInformatique& parc)
{
    const std::size_t quota = parc.getQuotaHebdomadaire();

    if (quota == 0) {
        return;
    }

    std::filesystem::create_directories(DOSSIER_DONNEES);

    std::ofstream fichier(FICHIER_QUOTA);

    if (!fichier) {
        throw std::runtime_error("Impossible de sauvegarder le quota.");
    }

    fichier << quota << '\n';
}

// Chargement du quota hebdomadaire.
void chargerQuota(uin::ParcInformatique& parc)
{
    std::ifstream fichier(FICHIER_QUOTA);

    if (!fichier) {
        return;
    }

    std::size_t quota{};

    if (!(fichier >> quota) || quota == 0) {
        throw std::runtime_error("Le fichier du quota est invalide.");
    }

    parc.definirQuotaHebdomadaire(quota);
}

std::string saisirTexte(const std::string& message)
{
std::string valeur;

while (true) {
    std::cout << message;
    std::getline(std::cin, valeur);

    if (!valeur.empty()) {
        return valeur;
    }

    std::cout << "Cette valeur ne peut pas être vide.\n";
}

}

int saisirChoix(const std::string& message, int minimum, int maximum)
{
int choix{};

while (true) {
    std::cout << message;

    if (std::cin >> choix && choix >= minimum && choix <= maximum) {
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );
        return choix;
    }

    std::cout << "Choix invalide.\n";
    std::cin.clear();
    std::cin.ignore(
        std::numeric_limits<std::streamsize>::max(), '\n'
    );
}

}

uin::creneau saisirCreneau()
{
std::cout << "\n--- Créneau de réservation ---\n";

const std::string date =
    saisirTexte("Date (JJ/MM/AAAA) : ");

const std::string debut =
    saisirTexte("Heure de début (HH:MM) : ");

const std::string fin =
    saisirTexte("Heure de fin (HH:MM) : ");

return uin::creneau(date, debut, fin);

}

uin::EtatPoste saisirEtatPoste()
{
std::cout << "\n1. Disponible\n";
std::cout << "2. Occupé\n";
std::cout << "3. En panne\n";
std::cout << "4. En maintenance\n";

switch (saisirChoix("Nouvel état : ", 1, 4)) {
case 1: return uin::EtatPoste::Disponible;
case 2: return uin::EtatPoste::Occupe;
case 3: return uin::EtatPoste::EnPanne;
default: return uin::EtatPoste::EnMaintenance;
}

}

const char* libelleEtat(uin::EtatIncident etat)
{
switch (etat) {
case uin::EtatIncident::Signale: return "Signalé";
case uin::EtatIncident::EnCours: return "En cours";
case uin::EtatIncident::Resolu: return "Résolu";
}

return "Inconnu";

}

const char* libelleEtatPoste(uin::EtatPoste etat)
{
switch (etat) {
case uin::EtatPoste::Disponible: return "Disponible";
case uin::EtatPoste::Occupe: return "Occupé";
case uin::EtatPoste::EnPanne: return "En panne";
case uin::EtatPoste::EnMaintenance: return "En maintenance";
}

return "Inconnu";

}

// Sauvegarde les données dans les fichiers CSV.
void sauvegarderDonnees(
const uin::ParcInformatique& parc,
const uin::GestionIncidents& gestion
)
{
std::filesystem::create_directories(DOSSIER_DONNEES);

uin::DepotCsv::sauvegarderLaboratoires(
    parc.getLaboratoires(),
    FICHIER_LABORATOIRES
);

uin::DepotCsv::sauvegarderReservations(
    parc.getReservations(),
    FICHIER_RESERVATIONS
);

uin::DepotCsv::sauvegarderIncidents(
    gestion.getIncidents(),
    FICHIER_INCIDENTS
);

}

// Chargement automatique des données.
void chargerDonnees(
uin::ParcInformatique& parc,
uin::GestionIncidents& gestion
)
{
std::filesystem::create_directories(DOSSIER_DONNEES);

if (std::filesystem::exists(FICHIER_LABORATOIRES)) {
    const auto laboratoires =
        uin::DepotCsv::chargerLaboratoires(FICHIER_LABORATOIRES);

    for (const auto& laboratoire : laboratoires) {
        parc.ajouterLaboratoire(laboratoire);
    }
}

if (std::filesystem::exists(FICHIER_RESERVATIONS)) {
    const auto reservations =
        uin::DepotCsv::chargerReservations(FICHIER_RESERVATIONS);

    for (const auto& reservation : reservations) {
        parc.ajouterReservationRestauree(reservation);
    }
}

if (std::filesystem::exists(FICHIER_INCIDENTS)) {
    auto incidents =
        uin::DepotCsv::chargerIncidents(FICHIER_INCIDENTS);

    for (auto& incident : incidents) {
        gestion.restaurerIncident(std::move(incident));
    }
}

}

void ajouterLaboratoire(uin::ParcInformatique& parc)
{
std::cout << "\n=== Ajouter un laboratoire ===\n";

const std::string id = saisirTexte("Identifiant : ");
const std::string nom = saisirTexte("Nom : ");
const std::string localisation = saisirTexte("Localisation : ");

uin::Laboratoire laboratoire(id, nom, localisation);

const int nombre = saisirChoix(
    "Nombre de postes à ajouter (1 à 100) : ", 1, 100
);

for (int i = 0; i < nombre; ++i) {
    std::cout << "\nPoste " << i + 1 << '\n';

    const std::string idPoste =
        saisirTexte("Identifiant : ");

    const std::string marque =
        saisirTexte("Marque : ");

    const std::string modele =
        saisirTexte("Modèle : ");

    laboratoire.ajouterPoste(
        uin::Poste(idPoste, marque, modele)
    );
}

parc.ajouterLaboratoire(laboratoire);

std::cout << "\nLaboratoire ajouté avec succès.\n";

}

void changerEtat(uin::ParcInformatique& parc)
{
std::cout << "\n=== Modifier l'état d'un poste ===\n";

const std::string id =
    saisirTexte("Identifiant du poste : ");

const uin::EtatPoste etat = saisirEtatPoste();

parc.changerEtatPoste(id, etat);

std::cout << "État du poste modifié.\n";

}

void reserverPoste(uin::ParcInformatique& parc)
{
std::cout << "\n=== Réserver un poste ===\n";

const std::string idReservation =
    saisirTexte("Identifiant de réservation : ");

const uin::creneau c = saisirCreneau();

const std::string idPoste =
    saisirTexte("Identifiant du poste : ");

const std::string idEtudiant =
    saisirTexte("Matricule de l'étudiant : ");

const uin::ReservationPoste reservation(
    idReservation, c, idPoste, idEtudiant
);

parc.reserverPoste(reservation);

std::cout << "Réservation du poste effectuée.\n";

}

void reserverLaboratoire(uin::ParcInformatique& parc)
{
std::cout << "\n=== Réserver un laboratoire ===\n";

const std::string idReservation =
    saisirTexte("Identifiant de réservation : ");

const uin::creneau c = saisirCreneau();

const std::string idLaboratoire =
    saisirTexte("Identifiant du laboratoire : ");

const std::string codeUE =
    saisirTexte("Code de l'UE : ");

const std::string idEnseignant =
    saisirTexte("Identifiant de l'enseignant : ");

const uin::ReservationLaboratoire reservation(
    idReservation, c, idLaboratoire, codeUE, idEnseignant
);

parc.reserverLaboratoire(reservation);

std::cout << "Réservation du laboratoire effectuée.\n";

}

void definirQuota(uin::ParcInformatique& parc)
{
std::cout << "\n=== Définir le quota hebdomadaire ===\n";

const int quota = saisirChoix(
    "Nombre maximal de réservations par étudiant (1 à 50) : ",
    1, 50
);

parc.definirQuotaHebdomadaire(
    static_cast<std::size_t>(quota)
);

std::cout << "Quota configuré.\n";

}

void declarerIncident(uin::GestionIncidents& gestion)
{
std::cout << "\n=== Déclarer un incident ===\n";

const std::string id =
    saisirTexte("Identifiant de l'incident : ");

const std::string idPoste =
    saisirTexte("Identifiant du poste : ");

const std::string description =
    saisirTexte("Description : ");

const std::string date =
    saisirTexte("Date (JJ/MM/AAAA) : ");

gestion.declarer(
    uin::Incident(id, idPoste, description, date)
);

std::cout << "Incident déclaré.\n";

}

void traiterIncident(uin::GestionIncidents& gestion)
{
std::cout << "\n=== Traiter un incident ===\n";

const std::string id =
    saisirTexte("Identifiant de l'incident : ");

std::cout << "1. Commencer le traitement\n";
std::cout << "2. Ajouter une intervention\n";
std::cout << "3. Résoudre l'incident\n";

switch (saisirChoix("Votre choix : ", 1, 3)) {

case 1:
    gestion.commencerTraitement(id);
    std::cout << "Traitement commencé.\n";
    break;

case 2: {
    uin::Intervention intervention;

    intervention.responsable =
        saisirTexte("Responsable : ");

    intervention.description =
        saisirTexte("Description de l'intervention : ");

    intervention.date =
        saisirTexte("Date : ");

    gestion.enregistrerIntervention(id, intervention);

    std::cout << "Intervention enregistrée.\n";
    break;
}

case 3:
    gestion.resoudre(id);
    std::cout << "Incident résolu.\n";
    break;
}

}

void afficherIncidents(const uin::GestionIncidents& gestion)
{
std::cout << "\n=== Liste des incidents ===\n";

if (gestion.getIncidents().empty()) {
    std::cout << "Aucun incident enregistré.\n";
    return;
}

for (const auto& incident : gestion.getIncidents()) {
    std::cout << "\nIdentifiant : " << incident.getId()
              << "\nPoste : " << incident.getIdPoste()
              << "\nDescription : " << incident.getDescription()
              << "\nDate : " << incident.getDateSignalement()
              << "\nÉtat : " << libelleEtat(incident.getEtat())
              << '\n';
}

}

// Nouveau : rapport général du parc.
void afficherRapport(
const uin::ParcInformatique& parc,
const uin::GestionIncidents& gestion
)
{
std::size_t totalPostes = 0;
std::size_t disponibles = 0;
std::size_t occupes = 0;
std::size_t enPanne = 0;
std::size_t enMaintenance = 0;

std::cout << "\n========================================\n";
std::cout << "       RAPPORT GENERAL DU PARC\n";
std::cout << "========================================\n";

std::cout << "\n--- Laboratoires et postes ---\n";

for (const auto& laboratoire : parc.getLaboratoires()) {
    std::cout << "\nLaboratoire : " << laboratoire.getNom()
              << "\nIdentifiant : " << laboratoire.getId()
              << "\nLocalisation : " << laboratoire.getLocalisation()
              << "\nNombre de postes : "
              << laboratoire.getNombrePostes() << '\n';

    for (const auto& poste : laboratoire.getPostes()) {
        ++totalPostes;

        switch (poste.getEtat()) {
        case uin::EtatPoste::Disponible:
            ++disponibles;
            break;
        case uin::EtatPoste::Occupe:
            ++occupes;
            break;
        case uin::EtatPoste::EnPanne:
            ++enPanne;
            break;
        case uin::EtatPoste::EnMaintenance:
            ++enMaintenance;
            break;
        }

        std::cout << "  Poste : " << poste.getId()
                  << " | " << poste.getMarque()
                  << " | " << poste.getModele()
                  << " | État : "
                  << libelleEtatPoste(poste.getEtat())
                  << '\n';
    }
}

std::cout << "\n--- Statistiques des postes ---\n";
std::cout << "Nombre de laboratoires : "
          << parc.getLaboratoires().size() << '\n';
std::cout << "Nombre total de postes : " << totalPostes << '\n';
std::cout << "Disponibles : " << disponibles << '\n';
std::cout << "Occupés : " << occupes << '\n';
std::cout << "En panne : " << enPanne << '\n';
std::cout << "En maintenance : " << enMaintenance << '\n';

std::cout << "\n--- Réservations ---\n";
std::cout << "Nombre total : "
          << parc.getNombreReservations() << '\n';

std::size_t reservationsActives = 0;

for (const auto& reservation : parc.getReservations()) {
    if (reservation->estActive()) {
        ++reservationsActives;
    }
}

std::cout << "Réservations actives : "
          << reservationsActives << '\n';

std::cout << "\n--- Incidents ---\n";

std::size_t signales = 0;
std::size_t enCours = 0;
std::size_t resolus = 0;

for (const auto& incident : gestion.getIncidents()) {
    switch (incident.getEtat()) {
    case uin::EtatIncident::Signale:
        ++signales;
        break;
    case uin::EtatIncident::EnCours:
        ++enCours;
        break;
    case uin::EtatIncident::Resolu:
        ++resolus;
        break;
    }
}

std::cout << "Nombre total : "
          << gestion.getNombreIncidents() << '\n';
std::cout << "Signalés : " << signales << '\n';
std::cout << "En cours : " << enCours << '\n';
std::cout << "Résolus : " << resolus << '\n';

std::cout << "\n========================================\n";
std::cout << "          FIN DU RAPPORT\n";
std::cout << "========================================\n";

}

// Nouveau : export des données CSV.
void exporterDonnees(
const uin::ParcInformatique& parc,
const uin::GestionIncidents& gestion
)
{
sauvegarderDonnees(parc, gestion);

std::cout << "\nExport CSV effectué avec succès.\n";
std::cout << "Fichiers exportés dans le dossier data/ :\n";
std::cout << "- laboratoires.csv\n";
std::cout << "- reservations.csv\n";
std::cout << "- incidents.csv\n";

}

void afficherMenu()
{
std::cout << "\n====================================\n";
std::cout << "     GESTION DU PARC INFORMATIQUE\n";
std::cout << "====================================\n";
std::cout << "1. Ajouter un laboratoire\n";
std::cout << "2. Modifier l'état d'un poste\n";
std::cout << "3. Réserver un poste\n";
std::cout << "4. Réserver un laboratoire\n";
std::cout << "5. Définir le quota hebdomadaire\n";
std::cout << "6. Déclarer un incident\n";
std::cout << "7. Traiter un incident\n";
std::cout << "8. Consulter les incidents\n";
std::cout << "9. Afficher le nombre de réservations\n";
std::cout << "10. Afficher le rapport général\n";
std::cout << "11. Exporter les données CSV\n";
std::cout << "0. Quitter\n";
std::cout << "====================================\n";
}

} // namespace

int main()
{
    uin::ParcInformatique parc;
    uin::GestionIncidents gestion(parc);

    std::cout << "\n=== CONFIGURATION DU CONTEXTE ACADEMIQUE ===\n";

    // Création de la promotion
    const std::string nomPromotion =
        saisirTexte("Nom de la promotion : ");

    uin::Promotion promotion(nomPromotion);

    // Inscription de l'étudiant
    std::cout << "\n--- Étudiant ---\n";

    const std::string matricule =
        saisirTexte("Matricule (ex: UIN-2026-001) : ");

    const std::string nomEtudiant =
        saisirTexte("Nom : ");

    const std::string prenomEtudiant =
        saisirTexte("Prénom : ");

    uin::Etudiant etudiant(
        uin::Identite{
            uin::Matricule(matricule),
            nomEtudiant,
            prenomEtudiant
        }
    );

    promotion.inscrire(etudiant);

    // Création de l'UE
    std::cout << "\n--- Unité d'enseignement ---\n";

    const std::string codeUE =
        saisirTexte("Code de l'UE : ");

    const std::string intituleUE =
        saisirTexte("Intitulé de l'UE : ");

    uin::UE ue(codeUE, intituleUE, 3);

    // Création de l'enseignant
    std::cout << "\n--- Enseignant responsable ---\n";

    const std::string nomEnseignant =
        saisirTexte("Nom : ");

    const std::string prenomEnseignant =
        saisirTexte("Prénom : ");

    const std::string specialite =
        saisirTexte("Spécialité : ");

    uin::Enseignant enseignant(
        uin::EtatCivil{nomEnseignant, prenomEnseignant},
        uin::Grade::MaitreAssistant,
        specialite
    );

    enseignant.attribuerUE(codeUE);

    // Activation des contrôles académiques
    parc.configurerContexteAcademique(
        promotion,
        ue,
        enseignant
    );

    std::cout << "\nContexte académique configuré avec succès.\n";

std::cout << "\nUIN-Campus - Gestion du parc informatique\n";

try {
    chargerDonnees(parc, gestion);
    chargerQuota(parc);
    chargerQuota(parc);
    std::cout << "Données précédentes chargées avec succès.\n";
}
catch (const std::exception& e) {
    std::cerr << "\nErreur lors du chargement : "
              << e.what() << '\n';
    return 1;
}

bool continuer = true;

while (continuer) {
    afficherMenu();

    const int choix = saisirChoix("Votre choix : ", 0, 11);

    try {
        switch (choix) {

        case 1:
            ajouterLaboratoire(parc);
            break;

        case 2:
            changerEtat(parc);
            break;

        case 3:
            reserverPoste(parc);
            break;

        case 4:
            reserverLaboratoire(parc);
            break;

        case 5:
            definirQuota(parc);
            sauvegarderQuota(parc);
            break;

        case 6:
            declarerIncident(gestion);
            break;

        case 7:
            traiterIncident(gestion);
            break;

        case 8:
            afficherIncidents(gestion);
            break;

        case 9:
            std::cout << "Nombre de réservations : "
                      << parc.getNombreReservations() << '\n';
            break;

        case 10:
            afficherRapport(parc, gestion);
            break;

        case 11:
            exporterDonnees(parc, gestion);
            break;

        case 0:
            sauvegarderDonnees(parc, gestion);
            sauvegarderQuota(parc);
            continuer = false;
            std::cout << "Données sauvegardées.\n";
            std::cout << "Fermeture de l'application.\n";
            break;
        }

        if (choix >= 1 && choix <= 7) {
            sauvegarderDonnees(parc, gestion);
            std::cout << "Données sauvegardées dans data/.\n";
        }
    }
    catch (const std::exception& e) {
        std::cerr << "\nErreur : " << e.what() << '\n';
    }
}

return 0;

}