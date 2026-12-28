#pragma once

#include <vector>
#include <memory>
#include <string>
#include <cstddef>

#include "uincampus/reservation.hpp"
#include "uincampus/reservation_laboratoire.hpp"
#include "uincampus/reservation_poste.hpp"
#include "uincampus/laboratoire.hpp"
#include "uincampus/poste.hpp"

#include "uincampus/promotion.hpp"
#include "uincampus/ue.hpp"
#include "uincampus/enseignant.hpp"

namespace uin {

class ParcInformatique {
private:
std::vector<Laboratoire> laboratoires_;
std::vector<std::shared_ptr<Reservation>> reservations_;

std::size_t quotaHebdomadaire_ = 0;

const Promotion* promotion_ = nullptr;
const UE* ue_ = nullptr;
const Enseignant* enseignantResponsable_ = nullptr;

public:
void configurerContexteAcademique(
const Promotion& promotion,
const UE& ue,
const Enseignant& enseignant
);

void ajouterLaboratoire(const Laboratoire& laboratoire);

void changerEtatPoste(
    const std::string& idPoste,
    EtatPoste nouvelEtat
);

void reserverPoste(
    const ReservationPoste& reservation
);

void reserverLaboratoire(
    const ReservationLaboratoire& reservation
);

[[nodiscard]] bool posteDisponible(
    const std::string& idPoste,
    const creneau& creneau
) const;

[[nodiscard]] bool laboratoireDisponible(
    const std::string& idLaboratoire,
    const creneau& creneau
) const;

[[nodiscard]] std::size_t getNombreReservations() const;

void definirQuotaHebdomadaire(std::size_t quota);

[[nodiscard]] std::size_t getQuotaHebdomadaire() const;

[[nodiscard]] std::size_t compterReservationsEtudiant(
    const std::string& idEtudiant,
    const std::string& date
) const;

[[nodiscard]] const std::vector<Laboratoire>&
getLaboratoires() const;

[[nodiscard]] const std::vector<std::shared_ptr<Reservation>>&
getReservations() const;

void ajouterReservationRestauree(
    std::shared_ptr<Reservation> reservation
);

};

}