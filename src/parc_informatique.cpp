#include "uincampus/parc_informatique.hpp"
#include <chrono>
#include <string>

#include <stdexcept>

namespace {

std::chrono::sys_days debutSemaine(const std::string& date) {
    int jour = std::stoi(date.substr(0, 2));
    int mois = std::stoi(date.substr(3, 2));
    int annee = std::stoi(date.substr(6, 4));

    using namespace std::chrono;

    sys_days dateJour =
        year{annee} /
        month{static_cast<unsigned>(mois)} /
        day{static_cast<unsigned>(jour)};

    weekday jourSemaine{dateJour};

    return dateJour - days{jourSemaine.iso_encoding() - 1};
}

}


namespace uin {

void ParcInformatique::definirQuotaHebdomadaire(
    std::size_t quota
) {
    if (quota == 0) {
        throw std::invalid_argument(
            "Le quota doit etre superieur a zero."
        );
    }

    quotaHebdomadaire_ = quota;
}

std::size_t ParcInformatique::compterReservationsEtudiant(
    const std::string& idEtudiant,
    const std::string& date
) const {
    std::size_t total = 0;

    auto semaineDemandee = debutSemaine(date);

    for (const auto& reservation : reservations_) {
        if (!reservation->estActive()) {
            continue;
        }

        if (reservation->getType() == "Poste informatique") {
            const auto* r =
                dynamic_cast<const ReservationPoste*>(
                    reservation.get()
                );

            if (r != nullptr &&
                r->getIdEtudiant() == idEtudiant &&
                debutSemaine(
                    reservation->getCreneau().getDate()
                ) == semaineDemandee) {
                ++total;
            }
        }
    }

    return total;
}

void ParcInformatique::ajouterLaboratoire(
    const Laboratoire& laboratoire
) {
    for (const auto& lab : laboratoires_) {
        if (lab.getId() == laboratoire.getId()) {
            throw std::invalid_argument(
                "Ce laboratoire existe deja."
            );
        }
    }

    laboratoires_.push_back(laboratoire);
}

void ParcInformatique::changerEtatPoste(
    const std::string& idPoste,
    EtatPoste nouvelEtat
) {
    for (auto& laboratoire : laboratoires_) {
        if (laboratoire.contientPoste(idPoste)) {
            laboratoire.changerEtatPoste(
                idPoste,
                nouvelEtat
            );
            return;
        }
    }

    throw std::invalid_argument(
        "Aucun poste ne correspond a cet identifiant."
    );
}

bool ParcInformatique::posteDisponible(
    const std::string& idPoste,
    const creneau& creneau
) const {
    for (const auto& lab : laboratoires_) {
        const Poste* poste = lab.trouverPoste(idPoste);

        if (poste != nullptr) {
            if (poste->getEtat() != EtatPoste::Disponible) {
                return false;
            }

            for (const auto& reservation : reservations_) {
                if (reservation->getType() == "Poste informatique") {
                    const auto* r =
                        dynamic_cast<const ReservationPoste*>(
                            reservation.get()
                        );

                    if (r != nullptr &&
                        r->getIdPoste() == idPoste &&
                        reservation->estActive() &&
                        reservation->getCreneau().getDate()
                            == creneau.getDate()) {

                        const auto ancien = reservation->getCreneau();

                        if (ancien.getHeureDebut()
                                < creneau.getHeureFin() &&
                            creneau.getHeureDebut()
                                < ancien.getHeureFin()) {
                            return false;
                        }
                    }
                }
            }

            return true;
        }
    }

    return false;
}

bool ParcInformatique::laboratoireDisponible(
    const std::string& idLaboratoire,
    const creneau& creneau
) const {
    for (const auto& lab : laboratoires_) {
        if (lab.getId() == idLaboratoire) {
            for (const auto& reservation : reservations_) {
                if (reservation->getType() == "Laboratoire") {
                    const auto* r =
                        dynamic_cast<const ReservationLaboratoire*>(
                            reservation.get()
                        );

                    if (r != nullptr &&
                        r->getIdLaboratoire() == idLaboratoire &&
                        reservation->estActive() &&
                        reservation->getCreneau().getDate()
                            == creneau.getDate()) {

                        const auto ancien = reservation->getCreneau();

                        if (ancien.getHeureDebut()
                                < creneau.getHeureFin() &&
                            creneau.getHeureDebut()
                                < ancien.getHeureFin()) {
                            return false;
                        }
                    }
                }
            }

            return true;
        }
    }

    return false;
}

void ParcInformatique::reserverPoste(
    const ReservationPoste& reservation
) {
    if (quotaHebdomadaire_ == 0) {
    throw std::runtime_error(
        "Le quota hebdomadaire n'a pas ete defini."
    );
}

if (compterReservationsEtudiant(
        reservation.getIdEtudiant(),
        reservation.getCreneau().getDate()
    ) >= quotaHebdomadaire_) {
    throw std::runtime_error(
        "Quota hebdomadaire atteint pour cet etudiant."
    );
}
    if (!posteDisponible(
            reservation.getIdPoste(),
            reservation.getCreneau())) {
        throw std::runtime_error(
            "Poste indisponible ou deja reserve."
        );
    }

    reservations_.push_back(
        std::make_shared<ReservationPoste>(reservation)
    );
}

void ParcInformatique::reserverLaboratoire(
    const ReservationLaboratoire& reservation
) {
    if (!laboratoireDisponible(
            reservation.getIdLaboratoire(),
            reservation.getCreneau())) {
        throw std::runtime_error(
            "Laboratoire indisponible ou deja reserve."
        );
    }

    reservations_.push_back(
        std::make_shared<ReservationLaboratoire>(reservation)
    );
}

std::size_t ParcInformatique::getNombreReservations() const {
    return reservations_.size();
}

}
