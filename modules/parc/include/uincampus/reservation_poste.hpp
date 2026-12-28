#pragma once

#include "uincampus/reservation.hpp"

namespace uin {

class ReservationPoste : public Reservation {
private:
    std::string idPoste_;
    std::string idEtudiant_;

public:
    ReservationPoste(
        const std::string& id,
        const creneau& creneau,
        const std::string& idPoste,
        const std::string& idEtudiant
    );

    [[nodiscard]] std::string getIdPoste() const;
    [[nodiscard]] std::string getIdEtudiant() const;

    [[nodiscard]] std::string getType() const override;
};

}