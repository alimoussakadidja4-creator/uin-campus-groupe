#pragma once

#include <string>
#include "uincampus/creneau.hpp"

namespace uin {

class Reservation {
protected:
    std::string id_;
    creneau creneau_;
    bool active_;

public:
    Reservation(
        const std::string& id,
        const creneau& creneau
    );

    virtual ~Reservation() = default;

    [[nodiscard]] std::string getId() const;
    [[nodiscard]] creneau getCreneau() const;
    [[nodiscard]] bool estActive() const;

    void annuler();

    [[nodiscard]] virtual std::string getType() const = 0;
};

}