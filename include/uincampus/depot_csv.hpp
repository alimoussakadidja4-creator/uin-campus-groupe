#pragma once

#include "uincampus/laboratoire.hpp"
#include "uincampus/reservation.hpp"
#include "uincampus/incident.hpp"

#include <memory>
#include <string>
#include <vector>

namespace uin {

class DepotCsv {
public:
    static void sauvegarderLaboratoires(
        const std::vector<Laboratoire>& laboratoires,
        const std::string& chemin
    );

    [[nodiscard]] static std::vector<Laboratoire>
    chargerLaboratoires(const std::string& chemin);

    static void sauvegarderReservations(
        const std::vector<std::shared_ptr<Reservation>>& reservations,
        const std::string& chemin
    );

    [[nodiscard]] static std::vector<std::shared_ptr<Reservation>>
    chargerReservations(const std::string& chemin);

    static void sauvegarderIncidents(
    const std::vector<Incident>& incidents,
    const std::string& chemin
);

[[nodiscard]] static std::vector<Incident>
chargerIncidents(const std::string& chemin);
};

}