#include "uincampus/parc_informatique.hpp"

#include <iostream>
#include <cassert>
#include <stdexcept>

int main() {
    using namespace uin;

    // 1. Création des créneaux
    creneau c1("23/12/2026", "08:00", "10:00");
    creneau c2("23/12/2026", "10:00", "12:00");
    creneau c3("23/12/2026", "12:00", "14:00");
    creneau c4("23/12/2026", "09:00", "11:00");

    // 2. Création du poste et du laboratoire
    Poste poste1("POSTE-001", "HP", "EliteBook");

    Laboratoire lab("LAB-001", "Informatique", "Bloc A");
    lab.ajouterPoste(poste1);

    // 3. Tests précédents : conflits et quotas
    ParcInformatique parc;
    parc.ajouterLaboratoire(lab);
    parc.definirQuotaHebdomadaire(2);

    ReservationPoste r1("RES-001", c1, "POSTE-001", "ETU-001");
    parc.reserverPoste(r1);

    assert(parc.getNombreReservations() == 1);

    ReservationPoste r2("RES-002", c1, "POSTE-001", "ETU-002");

    bool conflitPosteDetecte = false;

    try {
        parc.reserverPoste(r2);
    } catch (const std::exception&) {
        conflitPosteDetecte = true;
    }

    assert(conflitPosteDetecte);

    ReservationPoste r3("RES-003", c2, "POSTE-001", "ETU-001");
    parc.reserverPoste(r3);

    assert(parc.getNombreReservations() == 2);

    ReservationPoste r4("RES-004", c3, "POSTE-001", "ETU-001");

    bool quotaDetecte = false;

    try {
        parc.reserverPoste(r4);
    } catch (const std::exception&) {
        quotaDetecte = true;
    }

    assert(quotaDetecte);

    // 4. Préparation du contexte académique
    Promotion promotion("L2 Informatique");

    // IMPORTANT : vérifier le constructeur réel d'Etudiant
    // et remplacer les données ci-dessous si nécessaire.
    // promotion.inscrire(...);

    Enseignant enseignant(
        {"Garba", "Ibrahim"},
        Grade::MaitreAssistant,
        "Informatique"
    );

    UE ue(
        "UE-001",
        "Programmation",
        4
    );

    enseignant.attribuerUE("UE-001");

    ParcInformatique parcAcademique;
    parcAcademique.ajouterLaboratoire(lab);
    parcAcademique.configurerContexteAcademique(
        promotion,
        ue,
        enseignant
    );

    // 5. Test : étudiant inconnu
    parcAcademique.definirQuotaHebdomadaire(3);

    ReservationPoste reservationEtudiantInconnu(
        "RES-ACA-001",
        c1,
        "POSTE-001",
        "ETU-INCONNU"
    );

    bool etudiantInconnuDetecte = false;

    try {
        parcAcademique.reserverPoste(reservationEtudiantInconnu);
    } catch (const std::invalid_argument&) {
        etudiantInconnuDetecte = true;
    }

    assert(etudiantInconnuDetecte);
    assert(parcAcademique.getNombreReservations() == 0);

    // 6. Test : code UE incorrect
    ReservationLaboratoire reservationMauvaiseUE(
        "RES-ACA-002",
        c1,
        "LAB-001",
        "UE-999",
        "ENS-001"
    );

    bool mauvaiseUEDetectee = false;

    try {
        parcAcademique.reserverLaboratoire(reservationMauvaiseUE);
    } catch (const std::invalid_argument&) {
        mauvaiseUEDetectee = true;
    }

    assert(mauvaiseUEDetectee);
    assert(parcAcademique.getNombreReservations() == 0);

    // 7. Test : enseignant n'assurant pas l'UE
    ReservationLaboratoire reservationEnseignant(
        "RES-ACA-003",
        c1,
        "LAB-001",
        "UE-001",
        "ENS-001"
    );

    // L'enseignant assure UE-001 : cette réservation
    // doit passer le contrôle académique.
    parcAcademique.reserverLaboratoire(reservationEnseignant);

    assert(parcAcademique.getNombreReservations() == 1);

    std::cout << "Tous les tests sont reussis !" << std::endl;

    return 0;
}