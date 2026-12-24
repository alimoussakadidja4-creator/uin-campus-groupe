#pragma once

#include "uincampus/reservation.hpp"

namespace uin {

class ReservationLaboratoire : public Reservation {
private:
    std::string idLaboratoire_;
    std::string codeUE_;
    std::string idEnseignant_;

public:
    ReservationLaboratoire(
        const std::string& id,
        const creneau& creneau,
        const std::string& idLaboratoire,
        const std::string& codeUE,
        const std::string& idEnseignant
    );

    [[nodiscard]] std::string getIdLaboratoire() const;
    [[nodiscard]] std::string getCodeUE() const;
    [[nodiscard]] std::string getIdEnseignant() const;

    [[nodiscard]] std::string getType() const override;
};

}