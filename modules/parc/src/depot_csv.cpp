#include "uincampus/depot_csv.hpp"

#include "uincampus/reservation_poste.hpp"
#include "uincampus/reservation_laboratoire.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include <memory>

namespace uin {

namespace {

// Protection des champs CSV
std::string protegerCsv(const std::string& valeur) {
    std::string resultat = "\"";

    for (char c : valeur) {
        if (c == '"') {
            resultat += "\"\"";
        } else {
            resultat += c;
        }
    }

    resultat += "\"";
    return resultat;
}

// Lecture d'une ligne CSV
std::vector<std::string> lireLigneCsv(
    const std::string& ligne
) {
    std::vector<std::string> champs;
    std::string champ;
    bool entreGuillemets = false;

    for (std::size_t i = 0; i < ligne.size(); ++i) {
        char c = ligne[i];

        if (c == '"') {
            if (entreGuillemets &&
                i + 1 < ligne.size() &&
                ligne[i + 1] == '"') {

                champ += '"';
                ++i;
            } else {
                entreGuillemets = !entreGuillemets;
            }
        } else if (c == ',' && !entreGuillemets) {
            champs.push_back(champ);
            champ.clear();
        } else {
            champ += c;
        }
    }

    if (entreGuillemets) {
        throw std::runtime_error(
            "Guillemets CSV non fermes."
        );
    }

    champs.push_back(champ);

    return champs;
}

// Conversion de l'état d'un poste
std::string nomEtat(EtatPoste etat) {
    switch (etat) {
        case EtatPoste::Disponible:
            return "Disponible";

        case EtatPoste::Occupe:
            return "Occupe";

        case EtatPoste::EnPanne:
            return "EnPanne";

        case EtatPoste::EnMaintenance:
            return "EnMaintenance";
    }

    throw std::runtime_error("Etat de poste inconnu.");
}

EtatPoste lireEtat(const std::string& valeur) {
    if (valeur == "Disponible")
        return EtatPoste::Disponible;

    if (valeur == "Occupe")
        return EtatPoste::Occupe;

    if (valeur == "EnPanne")
        return EtatPoste::EnPanne;

    if (valeur == "EnMaintenance")
        return EtatPoste::EnMaintenance;

    throw std::runtime_error(
        "Etat de poste invalide : " + valeur
    );
}

// Gestion des logiciels
std::string joindreLogiciels(
    const std::vector<std::string>& logiciels
) {
    std::ostringstream flux;

    for (std::size_t i = 0; i < logiciels.size(); ++i) {
        if (i > 0) {
            flux << ';';
        }

        flux << logiciels[i];
    }

    return flux.str();
}

std::vector<std::string> separerLogiciels(
    const std::string& texte
) {
    std::vector<std::string> logiciels;
    std::istringstream flux(texte);
    std::string logiciel;

    while (std::getline(flux, logiciel, ';')) {
        if (!logiciel.empty()) {
            logiciels.push_back(logiciel);
        }
    }

    return logiciels;
}

} // namespace


// =====================================================
// SAUVEGARDE DES LABORATOIRES
// =====================================================

void DepotCsv::sauvegarderLaboratoires(
    const std::vector<Laboratoire>& laboratoires,
    const std::string& chemin
) {
    std::ofstream fichier(chemin);

    if (!fichier) {
        throw std::runtime_error(
            "Impossible de creer le fichier : " + chemin
        );
    }

    fichier
        << "id_laboratoire,nom,localisation,id_poste,"
        << "marque,modele,etat,logiciels\n";

    for (const auto& laboratoire : laboratoires) {

        if (laboratoire.getPostes().empty()) {
            fichier
                << protegerCsv(laboratoire.getId()) << ','
                << protegerCsv(laboratoire.getNom()) << ','
                << protegerCsv(laboratoire.getLocalisation())
                << ",,,,,\n";

            continue;
        }

        for (const auto& poste : laboratoire.getPostes()) {
            fichier
                << protegerCsv(laboratoire.getId()) << ','
                << protegerCsv(laboratoire.getNom()) << ','
                << protegerCsv(laboratoire.getLocalisation()) << ','
                << protegerCsv(poste.getId()) << ','
                << protegerCsv(poste.getMarque()) << ','
                << protegerCsv(poste.getModele()) << ','
                << protegerCsv(nomEtat(poste.getEtat())) << ','
                << protegerCsv(
                    joindreLogiciels(poste.getLogiciels())
                )
                << '\n';
        }
    }

    if (!fichier) {
        throw std::runtime_error(
            "Erreur pendant la sauvegarde des laboratoires."
        );
    }
}


// =====================================================
// CHARGEMENT DES LABORATOIRES
// =====================================================

std::vector<Laboratoire> DepotCsv::chargerLaboratoires(
    const std::string& chemin
) {
    std::ifstream fichier(chemin);

    if (!fichier) {
        throw std::runtime_error(
            "Impossible d'ouvrir le fichier : " + chemin
        );
    }

    std::vector<Laboratoire> laboratoires;
    std::string ligne;
    std::size_t numeroLigne = 0;

    while (std::getline(fichier, ligne)) {
        ++numeroLigne;

        if (numeroLigne == 1 || ligne.empty()) {
            continue;
        }

        try {
            auto champs = lireLigneCsv(ligne);

            if (champs.size() != 8) {
                throw std::runtime_error(
                    "Nombre de colonnes incorrect."
                );
            }

            auto laboratoireTrouve = laboratoires.end();

            for (auto it = laboratoires.begin();
                 it != laboratoires.end(); ++it) {

                if (it->getId() == champs[0]) {
                    laboratoireTrouve = it;
                    break;
                }
            }

            if (laboratoireTrouve == laboratoires.end()) {
                laboratoires.emplace_back(
                    champs[0],
                    champs[1],
                    champs[2]
                );

                laboratoireTrouve = laboratoires.end() - 1;
            } else if (
                laboratoireTrouve->getNom() != champs[1] ||
                laboratoireTrouve->getLocalisation() != champs[2]
            ) {
                throw std::runtime_error(
                    "Informations incoherentes pour le laboratoire."
                );
            }

            if (champs[3].empty()) {
                continue;
            }

            Poste poste(
                champs[3],
                champs[4],
                champs[5]
            );

            poste.changerEtat(lireEtat(champs[6]));

            for (const auto& logiciel :
                 separerLogiciels(champs[7])) {

                poste.installerLogiciel(logiciel);
            }

            laboratoireTrouve->ajouterPoste(poste);

        } catch (const std::exception& erreur) {
            throw std::runtime_error(
                "Erreur CSV ligne " +
                std::to_string(numeroLigne) +
                " : " + erreur.what()
            );
        }
    }

    return laboratoires;
}


// =====================================================
// SAUVEGARDE DES RESERVATIONS
// =====================================================

void DepotCsv::sauvegarderReservations(
    const std::vector<std::shared_ptr<Reservation>>& reservations,
    const std::string& chemin
) {
    std::ofstream fichier(chemin);

    if (!fichier) {
        throw std::runtime_error(
            "Impossible de creer le fichier : " + chemin
        );
    }

    fichier
        << "type,id,date,heure_debut,heure_fin,active,"
        << "id_poste,id_etudiant,id_laboratoire,code_ue,"
        << "id_enseignant\n";

    for (const auto& reservation : reservations) {

        if (!reservation) {
            continue;
        }

        auto c = reservation->getCreneau();

        std::string idPoste;
        std::string idEtudiant;
        std::string idLaboratoire;
        std::string codeUE;
        std::string idEnseignant;

        if (auto poste =
            std::dynamic_pointer_cast<ReservationPoste>(
                reservation
            )) {

            idPoste = poste->getIdPoste();
            idEtudiant = poste->getIdEtudiant();

        } else if (auto laboratoire =
            std::dynamic_pointer_cast<ReservationLaboratoire>(
                reservation
            )) {

            idLaboratoire =
                laboratoire->getIdLaboratoire();

            codeUE = laboratoire->getCodeUE();

            idEnseignant =
                laboratoire->getIdEnseignant();

        } else {
            throw std::runtime_error(
                "Type de reservation non reconnu."
            );
        }

        fichier
            << protegerCsv(reservation->getType()) << ','
            << protegerCsv(reservation->getId()) << ','
            << protegerCsv(c.getDate()) << ','
            << protegerCsv(c.getHeureDebut()) << ','
            << protegerCsv(c.getHeureFin()) << ','
            << (reservation->estActive() ? "1" : "0") << ','
            << protegerCsv(idPoste) << ','
            << protegerCsv(idEtudiant) << ','
            << protegerCsv(idLaboratoire) << ','
            << protegerCsv(codeUE) << ','
            << protegerCsv(idEnseignant)
            << '\n';
    }

    if (!fichier) {
        throw std::runtime_error(
            "Erreur pendant la sauvegarde des reservations."
        );
    }
}


// =====================================================
// CHARGEMENT DES RESERVATIONS
// =====================================================

std::vector<std::shared_ptr<Reservation>>
DepotCsv::chargerReservations(
    const std::string& chemin
) {
    std::ifstream fichier(chemin);

    if (!fichier) {
        throw std::runtime_error(
            "Impossible d'ouvrir le fichier : " + chemin
        );
    }

    std::vector<std::shared_ptr<Reservation>> reservations;

    std::string ligne;
    std::size_t numeroLigne = 0;

    while (std::getline(fichier, ligne)) {
        ++numeroLigne;

        if (numeroLigne == 1 || ligne.empty()) {
            continue;
        }

        try {
            auto champs = lireLigneCsv(ligne);

            if (champs.size() != 11) {
                throw std::runtime_error(
                    "Nombre de colonnes incorrect."
                );
            }

            creneau c(
                champs[2],
                champs[3],
                champs[4]
            );

            std::shared_ptr<Reservation> reservation;

            if (champs[0] == "Poste informatique") {

                reservation =
                    std::make_shared<ReservationPoste>(
                        champs[1],
                        c,
                        champs[6],
                        champs[7]
                    );

            } else if (champs[0] == "Laboratoire") {

                reservation =
                    std::make_shared<ReservationLaboratoire>(
                        champs[1],
                        c,
                        champs[8],
                        champs[9],
                        champs[10]
                    );

            } else {
                throw std::runtime_error(
                    "Type de reservation inconnu."
                );
            }

            if (champs[5] == "0") {
                reservation->restaurerAnnulee();
            } else if (champs[5] != "1") {
                throw std::runtime_error(
                    "Etat de reservation invalide."
                );
            }

            for (const auto& existante : reservations) {
                if (existante->getId() == reservation->getId()) {
                    throw std::runtime_error(
                        "Identifiant de reservation duplique."
                    );
                }
            }

            reservations.push_back(reservation);

        } catch (const std::exception& erreur) {
            throw std::runtime_error(
                "Erreur CSV ligne " +
                std::to_string(numeroLigne) +
                " : " + erreur.what()
            );
        }
    }

    return reservations;
}

// =====================================================
// SAUVEGARDE DES INCIDENTS
// =====================================================

void DepotCsv::sauvegarderIncidents(
const std::vector<Incident>& incidents,
const std::string& chemin
) {
std::ofstream fichier(chemin);

if (!fichier) {
    throw std::runtime_error(
        "Impossible de creer le fichier : " + chemin
    );
}

fichier << "id,id_poste,description,date_signalement,etat,"
           "responsable,description_intervention,date_intervention\n";

for (const auto& incident : incidents) {
    std::string etat;

    switch (incident.getEtat()) {
        case EtatIncident::Signale:
            etat = "Signale";
            break;
        case EtatIncident::EnCours:
            etat = "EnCours";
            break;
        case EtatIncident::Resolu:
            etat = "Resolu";
            break;
    }

    if (incident.getHistorique().empty()) {
        fichier
            << protegerCsv(incident.getId()) << ','
            << protegerCsv(incident.getIdPoste()) << ','
            << protegerCsv(incident.getDescription()) << ','
            << protegerCsv(incident.getDateSignalement()) << ','
            << protegerCsv(etat)
            << ",,,\n";
    } else {
        for (const auto& intervention : incident.getHistorique()) {
            fichier
                << protegerCsv(incident.getId()) << ','
                << protegerCsv(incident.getIdPoste()) << ','
                << protegerCsv(incident.getDescription()) << ','
                << protegerCsv(incident.getDateSignalement()) << ','
                << protegerCsv(etat) << ','
                << protegerCsv(intervention.responsable) << ','
                << protegerCsv(intervention.description) << ','
                << protegerCsv(intervention.date)
                << '\n';
        }
    }
}

if (!fichier) {
    throw std::runtime_error(
        "Erreur pendant la sauvegarde des incidents."
    );
}

}

// =====================================================
// CHARGEMENT DES INCIDENTS
// =====================================================

std::vector<Incident> DepotCsv::chargerIncidents(
    const std::string& chemin
) {
    std::ifstream fichier(chemin);

    if (!fichier) {
        throw std::runtime_error(
            "Impossible d'ouvrir le fichier : " + chemin
        );
    }

    struct DonneesIncident {
        std::string id;
        std::string idPoste;
        std::string description;
        std::string dateSignalement;
        EtatIncident etat;
        std::vector<Intervention> interventions;
    };

    std::vector<DonneesIncident> donnees;
    std::string ligne;
    std::size_t numeroLigne = 0;

    while (std::getline(fichier, ligne)) {
        ++numeroLigne;

        if (numeroLigne == 1 || ligne.empty()) {
            continue;
        }

        try {
            auto champs = lireLigneCsv(ligne);

            if (champs.size() != 8) {
                throw std::runtime_error(
                    "Nombre de colonnes incorrect."
                );
            }

            if (champs[0].empty() || champs[1].empty() ||
                champs[2].empty() || champs[3].empty()) {
                throw std::runtime_error(
                    "Informations obligatoires manquantes."
                );
            }

            EtatIncident etat;

            if (champs[4] == "Signale") {
                etat = EtatIncident::Signale;
            } else if (champs[4] == "EnCours") {
                etat = EtatIncident::EnCours;
            } else if (champs[4] == "Resolu") {
                etat = EtatIncident::Resolu;
            } else {
                throw std::runtime_error("Etat inconnu.");
            }

            bool vide = champs[5].empty() &&
                        champs[6].empty() &&
                        champs[7].empty();

            bool complet = !champs[5].empty() &&
                           !champs[6].empty() &&
                           !champs[7].empty();

            if (!vide && !complet) {
                throw std::runtime_error(
                    "Intervention incomplete."
                );
            }

            auto it = std::find_if(
                donnees.begin(),
                donnees.end(),
                [&champs](const DonneesIncident& d) {
                    return d.id == champs[0];
                }
            );

            if (it == donnees.end()) {
                donnees.push_back({
                    champs[0],
                    champs[1],
                    champs[2],
                    champs[3],
                    etat,
                    {}
                });

                it = donnees.end() - 1;
            } else {
                if (it->idPoste != champs[1] ||
                    it->description != champs[2] ||
                    it->dateSignalement != champs[3] ||
                    it->etat != etat) {
                    throw std::runtime_error(
                        "Informations incoherentes pour l'incident."
                    );
                }
            }

            if (complet) {
                if (etat == EtatIncident::Signale) {
                    throw std::runtime_error(
                        "Un incident signale ne peut pas "
                        "avoir d'intervention."
                    );
                }

                it->interventions.push_back({
                    champs[5],
                    champs[6],
                    champs[7]
                });
            }

        } catch (const std::exception& erreur) {
            throw std::runtime_error(
                "Erreur CSV ligne " +
                std::to_string(numeroLigne) +
                " : " + erreur.what()
            );
        }
    }

    std::vector<Incident> incidents;

    for (const auto& d : donnees) {
        try {
            if (d.etat == EtatIncident::Resolu &&
                d.interventions.empty()) {
                throw std::runtime_error(
                    "Un incident resolu doit avoir une intervention."
                );
            }

            Incident incident(
                d.id,
                d.idPoste,
                d.description,
                d.dateSignalement
            );

            if (d.etat == EtatIncident::EnCours ||
                d.etat == EtatIncident::Resolu) {
                incident.commencer();
            }

            for (const auto& intervention : d.interventions) {
                incident.ajouterIntervention(intervention);
            }

            if (d.etat == EtatIncident::Resolu) {
                incident.resoudre();
            }

            incidents.push_back(std::move(incident));

        } catch (const std::exception& erreur) {
            throw std::runtime_error(
                "Erreur lors de la restauration de l'incident " +
                d.id + " : " + erreur.what()
            );
        }
    }

    return incidents;
}

} // namespace uin