#include "uincampus/reservation.hpp"
#include <stdexcept>

namespace uin {

Reservation::Reservation(
    const std::string& id,
    const creneau& creneau
)
    : id_(id), creneau_(creneau), active_(true)
{
    if (id_.empty()) {
        throw std::invalid_argument(
            "L'identifiant de reservation est obligatoire."
        );
    }
}

std::string Reservation::getId() const {
    return id_;
}

creneau Reservation::getCreneau() const {
    return creneau_;
}

bool Reservation::estActive() const {
    return active_;
}

void Reservation::annuler() {
    active_ = false;
}

}