#include "uincampus/gestion_incidents.hpp"
#include "uincampus/parc_informatique.hpp"
#include "uincampus/creneau.hpp"

#include <iostream>
#include <stdexcept>

int main() {
    try {
        // Préparation du laboratoire, du poste et du parc.
        uin::Poste poste("PC-001", "HP", "ProDesk");

        uin::Laboratoire laboratoire(
            "LAB-001",
            "Informatique",
            "Bloc A"
        );

        laboratoire.ajouterPoste(poste);

        uin::ParcInformatique parc;
        parc.ajouterLaboratoire(laboratoire);

        uin::GestionIncidents gestion(parc);

        // Test 1 : un incident inexistant doit être introuvable.
        try {
            gestion.commencerTraitement("INC-INCONNU");
            throw std::runtime_error(
                "Un incident inexistant a ete accepte."
            );
        } catch (const std::out_of_range&) {
            std::cout << "OK : incident inexistant rejete.\n";
        }

        uin::creneau creneauTest(
            "26/12/2026",
            "08:00",
            "10:00"
        );

        // Déclaration du premier incident.
        gestion.declarer(
            uin::Incident(
                "INC-001",
                "PC-001",
                "Ordinateur ne demarre plus",
                "25/12/2026"
            )
        );

        // Test 2 : un identifiant ne peut pas être dupliqué.
        try {
            gestion.declarer(
                uin::Incident(
                    "INC-001",
                    "PC-001",
                    "Deuxieme declaration",
                    "25/12/2026"
                )
            );

            throw std::runtime_error(
                "Un identifiant duplique a ete accepte."
            );
        } catch (const std::invalid_argument&) {
            std::cout << "OK : identifiant duplique rejete.\n";
        }

        // Test 3 : un poste ne peut pas avoir deux incidents non résolus.
        try {
            gestion.declarer(
                uin::Incident(
                    "INC-002",
                    "PC-001",
                    "Deuxieme panne",
                    "25/12/2026"
                )
            );

            throw std::runtime_error(
                "Deux incidents sur le meme poste ont ete acceptes."
            );
        } catch (const std::invalid_argument&) {
            std::cout << "OK : deuxieme incident sur le poste rejete.\n";
        }

        if (parc.posteDisponible("PC-001", creneauTest)) {
            throw std::runtime_error(
                "Le poste devrait etre indisponible apres la declaration."
            );
        }

        std::cout << "OK : poste indisponible apres declaration.\n";

        // Début du traitement.
        gestion.commencerTraitement("INC-001");

        // Test 4 : un incident sans intervention ne peut pas être résolu.
        try {
            gestion.resoudre("INC-001");

            throw std::runtime_error(
                "Un incident sans intervention a ete resolu."
            );
        } catch (const std::logic_error&) {
            std::cout << "OK : resolution sans intervention rejetee.\n";
        }

        if (parc.posteDisponible("PC-001", creneauTest)) {
            throw std::runtime_error(
                "Le poste devrait rester indisponible pendant la maintenance."
            );
        }

        std::cout << "OK : poste indisponible pendant la maintenance.\n";

        // Enregistrement d'une intervention.
        gestion.enregistrerIntervention(
            "INC-001",
            {
                "Technicien",
                "Diagnostic et reparation du poste",
                "25/12/2026"
            }
        );

        // Résolution de l'incident.
        gestion.resoudre("INC-001");

        if (!parc.posteDisponible("PC-001", creneauTest)) {
            throw std::runtime_error(
                "Le poste devrait etre disponible apres resolution."
            );
        }

        const auto* incident = gestion.trouver("INC-001");

        if (incident == nullptr ||
            incident->getEtat() != uin::EtatIncident::Resolu ||
            gestion.getNombreIncidents() != 1) {
            throw std::runtime_error(
                "La verification de l'incident a echoue."
            );
        }

        std::cout << "OK : poste disponible apres resolution.\n";
        std::cout << "TEST REUSSI : gestion des incidents valide.\n";

    } catch (const std::exception& erreur) {
        std::cerr << "TEST ECHOUE : "
                  << erreur.what() << '\n';
        return 1;
    }

    return 0;
}
