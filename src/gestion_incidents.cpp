#include "uincampus/gestion_incidents.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace uin {

GestionIncidents::GestionIncidents(ParcInformatique& parc)
    : parc_(parc) {}

void GestionIncidents::declarer(Incident incident) {
    if (trouver(incident.getId()) != nullptr) {
        throw std::invalid_argument(
            "Un incident avec cet identifiant existe deja."
        );
    }

    for (const auto& existant : incidents_) {
        if (existant.getIdPoste() == incident.getIdPoste()
            && existant.getEtat() != EtatIncident::Resolu) {
            throw std::invalid_argument(
                "Ce poste possede deja un incident non resolu."
            );
        }
    }

    parc_.changerEtatPoste(
        incident.getIdPoste(),
        EtatPoste::EnPanne
    );

    incidents_.push_back(std::move(incident));
}

void GestionIncidents::commencerTraitement(
    const std::string& id
) {
    Incident* incident = trouver(id);

    if (incident == nullptr) {
        throw std::out_of_range("Incident introuvable.");
    }

    if (incident->getEtat() != EtatIncident::Signale) {
        throw std::logic_error(
            "L'incident ne peut pas commencer son traitement."
        );
    }

    parc_.changerEtatPoste(
        incident->getIdPoste(),
        EtatPoste::EnMaintenance
    );

    incident->commencer();
}

void GestionIncidents::enregistrerIntervention(
    const std::string& id,
    Intervention intervention
) {
    Incident* incident = trouver(id);

    if (incident == nullptr) {
        throw std::out_of_range("Incident introuvable.");
    }

    incident->ajouterIntervention(std::move(intervention));
}

void GestionIncidents::resoudre(const std::string& id) {
    Incident* incident = trouver(id);

    if (incident == nullptr) {
        throw std::out_of_range("Incident introuvable.");
    }

    if (incident->getEtat() != EtatIncident::EnCours) {
        throw std::logic_error(
            "L'incident doit etre en cours de traitement."
        );
    }

    if (incident->getHistorique().empty()) {
        throw std::logic_error(
            "Enregistrez au moins une intervention avant la resolution."
        );
    }

    parc_.changerEtatPoste(
        incident->getIdPoste(),
        EtatPoste::Disponible
    );

    incident->resoudre();
}

Incident* GestionIncidents::trouver(const std::string& id) {
    const auto it = std::find_if(
        incidents_.begin(),
        incidents_.end(),
        [&id](const Incident& incident) {
            return incident.getId() == id;
        }
    );

    return it != incidents_.end() ? &(*it) : nullptr;
}

const Incident* GestionIncidents::trouver(
    const std::string& id
) const {
    const auto it = std::find_if(
        incidents_.begin(),
        incidents_.end(),
        [&id](const Incident& incident) {
            return incident.getId() == id;
        }
    );

    return it != incidents_.end() ? &(*it) : nullptr;
}

const std::vector<Incident>&
GestionIncidents::getIncidents() const {
    return incidents_;
}

std::size_t GestionIncidents::getNombreIncidents() const {
    return incidents_.size();
}

}
