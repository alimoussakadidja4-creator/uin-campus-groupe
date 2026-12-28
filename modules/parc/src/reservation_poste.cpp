#include "uincampus/reservation_poste.hpp"
#include <stdexcept>

namespace uin {

ReservationPoste::ReservationPoste(
    const std::string& id,
    const creneau& creneau,
    const std::string& idPoste,
    const std::string& idEtudiant
)
    : Reservation(id, creneau),
      idPoste_(idPoste),
      idEtudiant_(idEtudiant)
{
    if (idPoste_.empty() || idEtudiant_.empty()) {
        throw std::invalid_argument(
            "Le poste et l'etudiant sont obligatoires."
        );
    }
}

std::string ReservationPoste::getIdPoste() const {
    return idPoste_;
}

std::string ReservationPoste::getIdEtudiant() const {
    return idEtudiant_;
}

std::string ReservationPoste::getType() const {
    return "Poste informatique";
}

}