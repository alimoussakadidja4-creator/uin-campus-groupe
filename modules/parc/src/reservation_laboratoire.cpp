#include "uincampus/reservation_laboratoire.hpp"
#include <stdexcept>

namespace uin {

ReservationLaboratoire::ReservationLaboratoire(
    const std::string& id,
    const creneau& creneau,
    const std::string& idLaboratoire,
    const std::string& codeUE,
    const std::string& idEnseignant
)
    : Reservation(id, creneau),
      idLaboratoire_(idLaboratoire),
      codeUE_(codeUE),
      idEnseignant_(idEnseignant)
{
    if (idLaboratoire_.empty() ||
        codeUE_.empty() ||
        idEnseignant_.empty()) {
        throw std::invalid_argument(
            "Les informations de reservation sont obligatoires."
        );
    }
}

std::string ReservationLaboratoire::getIdLaboratoire() const {
    return idLaboratoire_;
}

std::string ReservationLaboratoire::getCodeUE() const {
    return codeUE_;
}

std::string ReservationLaboratoire::getIdEnseignant() const {
    return idEnseignant_;
}

std::string ReservationLaboratoire::getType() const {
    return "Laboratoire";
}

}