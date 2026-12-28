#include "uincampus/depot_csv.hpp"
#include "uincampus/reservation_poste.hpp"
#include "uincampus/reservation_laboratoire.hpp"

#include <cassert>
#include <cstdio>
#include <iostream>
#include <memory>
#include <vector>

int main() {
using namespace uin;

const std::string chemin = "test_reservations.csv";

try {
    std::vector<std::shared_ptr<Reservation>> reservations;

    creneau c1("20/12/2026", "08:00", "10:00");
    creneau c2("21/12/2026", "10:00", "12:00");

    // Réservation d'un poste
    auto r1 = std::make_shared<ReservationPoste>(
        "RES-001",
        c1,
        "POSTE-001",
        "ETU-001"
    );

    // Réservation d'un laboratoire
    auto r2 = std::make_shared<ReservationLaboratoire>(
        "RES-002",
        c2,
        "LAB-001",
        "UE-INFO",
        "ENS-001"
    );

    // Annulation de la deuxième réservation
    r2->annuler();

    reservations.push_back(r1);
    reservations.push_back(r2);

    // Sauvegarde
    DepotCsv::sauvegarderReservations(
        reservations,
        chemin
    );

    // Chargement
    auto chargees =
        DepotCsv::chargerReservations(chemin);

    // Vérifications générales
    assert(chargees.size() == 2);

    // Vérification de la réservation du poste
    auto poste = std::dynamic_pointer_cast<ReservationPoste>(
        chargees[0]
    );

    assert(poste != nullptr);
    assert(poste->getId() == "RES-001");
    assert(poste->getIdPoste() == "POSTE-001");
    assert(poste->getIdEtudiant() == "ETU-001");
    assert(poste->estActive());

    // Vérification de la réservation du laboratoire
    auto laboratoire =
        std::dynamic_pointer_cast<ReservationLaboratoire>(
            chargees[1]
        );

    assert(laboratoire != nullptr);
    assert(laboratoire->getId() == "RES-002");
    assert(laboratoire->getIdLaboratoire() == "LAB-001");
    assert(laboratoire->getCodeUE() == "UE-INFO");
    assert(laboratoire->getIdEnseignant() == "ENS-001");

    // Vérification de la restauration de l'annulation
    assert(!laboratoire->estActive());

    std::remove(chemin.c_str());

    std::cout
        << "TEST REUSSI : reservations sauvegardees et restaurees."
        << std::endl;

} catch (const std::exception& erreur) {
    std::remove(chemin.c_str());

    std::cerr << "ERREUR : "
              << erreur.what() << std::endl;

    return 1;
}

return 0;

}
