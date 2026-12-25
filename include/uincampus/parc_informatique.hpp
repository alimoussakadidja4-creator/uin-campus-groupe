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

namespace uin {

class ParcInformatique {
private:
    std::vector<Laboratoire> laboratoires_;
    std::vector<std::shared_ptr<Reservation>> reservations_;
std::size_t quotaHebdomadaire_ =
0;
public:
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
void 
definirQuotaHebdomadaire(std::size_t quota);

[[nodiscard]] std::size_t
compterReservationsEtudiant(
const std::string& idEtudiant,
const std::string& date) const;
};

}
