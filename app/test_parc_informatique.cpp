#include "uincampus/parc_informatique.hpp"

#include <iostream>
#include <cassert>

int main() {
    using namespace uin;

    // 1. Creation d'un creneau
    creneau c1("23/12/2026", "08:00", "10:00");
    creneau c2("23/12/2026", "10:00", "12:00");
    creneau c3("23/12/2026", "12:00", "14:00");

    // 2. Creation d'un poste disponible
    Poste poste1("POSTE-001", "HP", "EliteBook");

    // 3. Creation d'un laboratoire
    Laboratoire lab("LAB-001", "Informatique", "Bloc A");
    lab.ajouterPoste(poste1);

    // 4. Creation du parc informatique
    ParcInformatique parc;
    parc.ajouterLaboratoire(lab);
    parc.definirQuotaHebdomadaire(2);

    // 5. Premiere reservation
    ReservationPoste r1(
        "RES-001", c1, "POSTE-001", "ETU-001"
    );

    parc.reserverPoste(r1);

    assert(parc.getNombreReservations() == 1);

    std::cout << "Premiere reservation acceptee !" << std::endl;

    // 6. Tentative de reservation au meme creneau
    ReservationPoste r2(
        "RES-002", c1, "POSTE-001", "ETU-002"
    );

    try {
        parc.reserverPoste(r2);
        std::cout << "ERREUR : le conflit n'a pas ete detecte."
                  << std::endl;
    }
    catch (const std::exception& e) {
        std::cout << "Conflit detecte : " << e.what() << std::endl;
    }

    assert(parc.getNombreReservations() == 1);

    std::cout << "Tous les tests sont termines !" << std::endl;

    // 7. Deuxieme reservation du meme etudiant
ReservationPoste r3(
    "RES-003", c2, "POSTE-001", "ETU-001"
);

parc.reserverPoste(r3);

assert(parc.getNombreReservations() == 2);

std::cout << "Deuxieme reservation acceptee !" << std::endl;

// 8. Troisieme reservation : quota depasse
ReservationPoste r4(
    "RES-004", c3, "POSTE-001", "ETU-001"
);

try {
    parc.reserverPoste(r4);
    std::cout << "ERREUR : le quota n'a pas ete respecte."
              << std::endl;
}
catch (const std::exception& e) {
    std::cout << "Quota respecte : " << e.what() << std::endl;
}

assert(parc.getNombreReservations() == 2);

    return 0;
}
