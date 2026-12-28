#include "uincampus/incident.hpp"

#include <stdexcept>
#include <utility>

namespace uin {

Incident::Incident(
    std::string id,
    std::string idPoste,
    std::string description,
    std::string dateSignalement
)
    : id_(std::move(id)),
      idPoste_(std::move(idPoste)),
      description_(std::move(description)),
      dateSignalement_(std::move(dateSignalement)),
      etat_(EtatIncident::Signale)
{
    if (id_.empty() || idPoste_.empty()
        || description_.empty() || dateSignalement_.empty()) {
        throw std::invalid_argument(
            "Les informations de l'incident sont obligatoires."
        );
    }
}

const std::string& Incident::getId() const {
    return id_;
}

const std::string& Incident::getIdPoste() const {
    return idPoste_;
}

const std::string& Incident::getDescription() const {
    return description_;
}

const std::string& Incident::getDateSignalement() const {
    return dateSignalement_;
}

EtatIncident Incident::getEtat() const {
    return etat_;
}

const std::vector<Intervention>& Incident::getHistorique() const {
    return historique_;
}

void Incident::commencer() {
    if (etat_ != EtatIncident::Signale) {
        throw std::logic_error(
            "Seul un incident signale peut passer en cours."
        );
    }

    etat_ = EtatIncident::EnCours;
}

void Incident::ajouterIntervention(Intervention intervention) {
    if (etat_ != EtatIncident::EnCours) {
        throw std::logic_error(
            "Une intervention exige un incident en cours."
        );
    }

    if (intervention.responsable.empty()
        || intervention.description.empty()
        || intervention.date.empty()) {
        throw std::invalid_argument(
            "Les informations de l'intervention sont obligatoires."
        );
    }

    historique_.push_back(std::move(intervention));
}

void Incident::resoudre() {
    if (etat_ != EtatIncident::EnCours) {
        throw std::logic_error(
            "Seul un incident en cours peut etre resolu."
        );
    }

    etat_ = EtatIncident::Resolu;
}

}
