#include "uincampus/gestion_incidents.hpp"

#include <stdexcept>
#include <utility>

namespace uin {

    GestionIncidents::GestionIncidents(ParcInformatique& parc)
    : parc_(parc)
{
}

void GestionIncidents::declarer(Incident incident)
{
    // Vérifier que l'identifiant n'existe pas déjà.
    if (trouver(incident.getId()) != nullptr) {
        throw std::invalid_argument(
            "Un incident avec cet identifiant existe deja."
        );
    }

    // Vérifier qu'un autre incident non résolu
    // ne concerne pas déjà ce poste.
    for (const auto& existant : incidents_) {
        if (existant.getIdPoste() == incident.getIdPoste()
            && existant.getEtat() != EtatIncident::Resolu) {
            throw std::invalid_argument(
                "Un incident non resolu existe deja pour ce poste."
            );
        }
    }

    // Mettre le poste en panne.
    parc_.changerEtatPoste(
        incident.getIdPoste(),
        EtatPoste::EnPanne
    );

    incidents_.push_back(std::move(incident));
}

void GestionIncidents::commencerTraitement(const std::string& idIncident)
{
    Incident* incident = trouver(idIncident);

    if (incident == nullptr) {
        throw std::out_of_range("Incident introuvable.");
    }

    // Le poste passe en maintenance.
    parc_.changerEtatPoste(
        incident->getIdPoste(),
        EtatPoste::EnMaintenance
    );

    incident->commencer();
}

void GestionIncidents::enregistrerIntervention(
    const std::string& idIncident,
    Intervention intervention
)
{
    Incident* incident = trouver(idIncident);

    if (incident == nullptr) {
        throw std::out_of_range("Incident introuvable.");
    }

    incident->ajouterIntervention(std::move(intervention));
}

void GestionIncidents::resoudre(const std::string& idIncident)
{
    Incident* incident = trouver(idIncident);

    if (incident == nullptr) {
        throw std::out_of_range("Incident introuvable.");
    }

    if (incident->getEtat() != EtatIncident::EnCours) {
        throw std::invalid_argument(
            "L'incident doit etre en cours de traitement."
        );
    }

    if (incident->getHistorique().empty()) {
        throw std::invalid_argument(
            "Une intervention doit etre enregistree avant la resolution."
        );
    }

    // Remettre le poste à l'état disponible.
    parc_.changerEtatPoste(
        incident->getIdPoste(),
        EtatPoste::Disponible
    );

    incident->resoudre();
}

Incident* GestionIncidents::trouver(const std::string& id)
{
    for (auto& incident : incidents_) {
        if (incident.getId() == id) {
            return &incident;
        }
    }

    return nullptr;
}

const Incident* GestionIncidents::trouver(const std::string& id) const
{
    for (const auto& incident : incidents_) {
        if (incident.getId() == id) {
            return &incident;
        }
    }

    return nullptr;
}

const std::vector<Incident>& GestionIncidents::getIncidents() const
{
    return incidents_;
}

std::size_t GestionIncidents::getNombreIncidents() const
{
    return incidents_.size();
}

void GestionIncidents::restaurerIncident(Incident incident)
{
    if (trouver(incident.getId()) != nullptr) {
        throw std::invalid_argument(
            "Un incident avec cet identifiant existe deja."
        );
    }

    incidents_.push_back(std::move(incident));
}

} // namespace uin
