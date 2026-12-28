#pragma once

#include "uincampus/incident.hpp"
#include "uincampus/parc_informatique.hpp"

#include <cstddef>
#include <string>
#include <vector>

namespace uin {

class GestionIncidents {
private:
ParcInformatique& parc_;
std::vector<Incident> incidents_;

public:
explicit GestionIncidents(ParcInformatique& parc);

void declarer(Incident incident);

// Restauration sans modifier l'état du poste.
void restaurerIncident(Incident incident);

void commencerTraitement(const std::string& id);

void enregistrerIntervention(
    const std::string& id,
    Intervention intervention
);

void resoudre(const std::string& id);

[[nodiscard]] Incident* trouver(const std::string& id);

[[nodiscard]] const Incident* trouver(
    const std::string& id
) const;

[[nodiscard]] const std::vector<Incident>&
getIncidents() const;

[[nodiscard]] std::size_t getNombreIncidents() const;

};

}