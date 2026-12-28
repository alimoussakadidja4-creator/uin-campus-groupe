#include "uincampus/depot_csv.hpp"
#include "uincampus/incident.hpp"

#include <cassert>
#include <cstdio>
#include <iostream>
#include <vector>

int main()
{
    using namespace uin;

    const std::string chemin = "test_incidents.csv";

    try {
        std::vector<Incident> incidents;

        // INCIDENT 1 : signalé
        Incident i1(
            "INC-001",
            "POSTE-001",
            "Probleme de connexion",
            "20/12/2026"
        );

        // INCIDENT 2 : en cours
        Incident i2(
            "INC-002",
            "POSTE-002",
            "Probleme de clavier",
            "21/12/2026"
        );

        i2.commencer();

        i2.ajouterIntervention({
            "Technicien 1",
            "Verification du clavier",
            "21/12/2026"
        });

        // INCIDENT 3 : résolu
        Incident i3(
            "INC-003",
            "POSTE-003",
            "Probleme de demarrage",
            "22/12/2026"
        );

        i3.commencer();

        i3.ajouterIntervention({
            "Technicien 2",
            "Diagnostic du poste",
            "22/12/2026"
        });

        i3.ajouterIntervention({
            "Technicien 2",
            "Resolution du probleme",
            "23/12/2026"
        });

        i3.resoudre();

        incidents.push_back(i1);
        incidents.push_back(i2);
        incidents.push_back(i3);

        // SAUVEGARDE
        DepotCsv::sauvegarderIncidents(
            incidents,
            chemin
        );

        // CHARGEMENT
        auto chargees = DepotCsv::chargerIncidents(chemin);

        // VERIFICATIONS GENERALES
        assert(chargees.size() == 3);

        // Vérification incident signalé
        assert(chargees[0].getId() == "INC-001");
        assert(chargees[0].getIdPoste() == "POSTE-001");
        assert(chargees[0].getEtat() == EtatIncident::Signale);
        assert(chargees[0].getHistorique().empty());

        // Vérification incident en cours
        assert(chargees[1].getId() == "INC-002");
        assert(chargees[1].getEtat() == EtatIncident::EnCours);
        assert(chargees[1].getHistorique().size() == 1);

        assert(
            chargees[1].getHistorique()[0].responsable
            == "Technicien 1"
        );

        // Vérification incident résolu
        assert(chargees[2].getId() == "INC-003");
        assert(chargees[2].getEtat() == EtatIncident::Resolu);
        assert(chargees[2].getHistorique().size() == 2);

        assert(
            chargees[2].getHistorique()[0].responsable
            == "Technicien 2"
        );

        assert(
            chargees[2].getHistorique()[1].description
            == "Resolution du probleme"
        );

        std::remove(chemin.c_str());

        std::cout
            << "TEST REUSSI : incidents sauvegardes et restaures."
            << std::endl;

    } catch (const std::exception& erreur) {
        std::remove(chemin.c_str());

        std::cerr << "ERREUR : "
                  << erreur.what() << std::endl;

        return 1;
    }

    return 0;
}