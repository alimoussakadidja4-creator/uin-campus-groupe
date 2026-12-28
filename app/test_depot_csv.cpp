#include "uincampus/depot_csv.hpp"

#include <cassert>
#include <cstdio>
#include <iostream>
#include <stdexcept>

int main() {
    using namespace uin;

    const std::string chemin = "test_laboratoires.csv";

    try {
        // 1. Création d'un laboratoire
        Laboratoire lab(
            "LAB-001",
            "Informatique",
            "Bloc A"
        );

        // 2. Création de deux postes
        Poste poste1(
            "POSTE-001",
            "HP",
            "EliteBook"
        );

        poste1.installerLogiciel("Code::Blocks");
        poste1.installerLogiciel("VS Code");

        Poste poste2(
            "POSTE-002",
            "Dell",
            "Latitude"
        );

        poste2.changerEtat(EtatPoste::EnMaintenance);

        lab.ajouterPoste(poste1);
        lab.ajouterPoste(poste2);

        // 3. Sauvegarde CSV
        std::vector<Laboratoire> laboratoires;
        laboratoires.push_back(lab);

        DepotCsv::sauvegarderLaboratoires(
            laboratoires,
            chemin
        );

        // 4. Chargement CSV
        auto charges =
            DepotCsv::chargerLaboratoires(chemin);

        // 5. Vérifications
        assert(charges.size() == 1);

        const auto& laboratoire = charges[0];

        assert(laboratoire.getId() == "LAB-001");
        assert(laboratoire.getNom() == "Informatique");
        assert(laboratoire.getLocalisation() == "Bloc A");

        assert(laboratoire.getNombrePostes() == 2);

        const Poste* p1 =
            laboratoire.trouverPoste("POSTE-001");

        assert(p1 != nullptr);
        assert(p1->getMarque() == "HP");
        assert(p1->getModele() == "EliteBook");
        assert(p1->getEtat() == EtatPoste::Disponible);
        assert(p1->possedeLogiciel("Code::Blocks"));
        assert(p1->possedeLogiciel("VS Code"));

        const Poste* p2 =
            laboratoire.trouverPoste("POSTE-002");

        assert(p2 != nullptr);
        assert(p2->getEtat() == EtatPoste::EnMaintenance);

        std::remove(chemin.c_str());

        std::cout
            << "TEST CSV REUSSI : sauvegarde et chargement corrects."
            << std::endl;

    } catch (const std::exception& erreur) {
        std::remove(chemin.c_str());
        std::cerr << "ERREUR : " << erreur.what() << std::endl;
        return 1;
    }

    return 0;
}
