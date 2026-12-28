#include "uincampus/parc_informatique.hpp"

#include <chrono>
#include <string>
#include <stdexcept>
#include <utility>
#include <memory>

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

bool creneauxSeChevauchent(
const uin::creneau& premier,
const uin::creneau& second
) {
if (premier.getDate() != second.getDate()) {
return false;
}

return premier.getHeureDebut() < second.getHeureFin()
    && second.getHeureDebut() < premier.getHeureFin();

}

bool identifiantReservationExiste(
const std::vector<std::shared_ptr<uin::Reservation>>& reservations,
const std::string& id
) {
for (const auto& reservation : reservations) {
if (reservation != nullptr &&
reservation->getId() == id) {
return true;
}
}

return false;

}

}

namespace uin {

void ParcInformatique::configurerContexteAcademique(
const Promotion& promotion,
const UE& ue,
const Enseignant& enseignant
) {
promotion_ = &promotion;
ue_ = &ue;
enseignantResponsable_ = &enseignant;
}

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

std::size_t ParcInformatique::getQuotaHebdomadaire() const {
return quotaHebdomadaire_;
}

std::size_t ParcInformatique::compterReservationsEtudiant(
const std::string& idEtudiant,
const std::string& date
) const {
std::size_t total = 0;
auto semaineDemandee = debutSemaine(date);

for (const auto& reservation : reservations_) {
    if (!reservation || !reservation->estActive()) {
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

    if (poste == nullptr) {
        continue;
    }

    if (poste->getEtat() != EtatPoste::Disponible) {
        return false;
    }

    for (const auto& reservation : reservations_) {
        if (!reservation || !reservation->estActive()) {
            continue;
        }

        if (reservation->getType() == "Poste informatique") {
            const auto* r =
                dynamic_cast<const ReservationPoste*>(
                    reservation.get()
                );

            if (r != nullptr &&
                r->getIdPoste() == idPoste &&
                creneauxSeChevauchent(
                    reservation->getCreneau(),
                    creneau
                )) {
                return false;
            }
        }

        if (reservation->getType() == "Laboratoire") {
            const auto* r =
                dynamic_cast<const ReservationLaboratoire*>(
                    reservation.get()
                );

            if (r != nullptr &&
                r->getIdLaboratoire() == lab.getId() &&
                creneauxSeChevauchent(
                    reservation->getCreneau(),
                    creneau
                )) {
                return false;
            }
        }
    }

    return true;
}

return false;

}

bool ParcInformatique::laboratoireDisponible(
const std::string& idLaboratoire,
const creneau& creneau
) const {
for (const auto& lab : laboratoires_) {
if (lab.getId() != idLaboratoire) {
continue;
}

    for (const auto& reservation : reservations_) {
        if (!reservation || !reservation->estActive()) {
            continue;
        }

        if (reservation->getType() == "Laboratoire") {
            const auto* r =
                dynamic_cast<const ReservationLaboratoire*>(
                    reservation.get()
                );

            if (r != nullptr &&
                r->getIdLaboratoire() == idLaboratoire &&
                creneauxSeChevauchent(
                    reservation->getCreneau(),
                    creneau
                )) {
                return false;
            }
        }

        if (reservation->getType() == "Poste informatique") {
            const auto* r =
                dynamic_cast<const ReservationPoste*>(
                    reservation.get()
                );

            if (r != nullptr &&
                lab.contientPoste(r->getIdPoste()) &&
                creneauxSeChevauchent(
                    reservation->getCreneau(),
                    creneau
                )) {
                return false;
            }
        }
    }

    return true;
}

return false;

}

void ParcInformatique::reserverPoste(
const ReservationPoste& reservation
) {
if (identifiantReservationExiste(
reservations_,
reservation.getId()
)) {
throw std::invalid_argument(
"Cet identifiant de reservation existe deja."
);
}

if (promotion_ != nullptr &&
    promotion_->chercher(reservation.getIdEtudiant()) == nullptr) {
    throw std::invalid_argument(
        "Etudiant inconnu dans la promotion : " +
        reservation.getIdEtudiant()
    );
}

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
        reservation.getCreneau()
    )) {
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
if (identifiantReservationExiste(
reservations_,
reservation.getId()
)) {
throw std::invalid_argument(
"Cet identifiant de reservation existe deja."
);
}

if (ue_ != nullptr &&
    ue_->code() != reservation.getCodeUE()) {
    throw std::invalid_argument(
        "Le code UE de la reservation ne correspond pas a l'UE configuree."
    );
}

if (enseignantResponsable_ != nullptr &&
    !enseignantResponsable_->assure(reservation.getCodeUE())) {
    throw std::invalid_argument(
        "L'enseignant responsable n'assure pas cette UE."
    );
}

if (!laboratoireDisponible(
        reservation.getIdLaboratoire(),
        reservation.getCreneau()
    )) {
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

const std::vector<Laboratoire>&
ParcInformatique::getLaboratoires() const {
return laboratoires_;
}

const std::vector<std::shared_ptr<Reservation>>&
ParcInformatique::getReservations() const {
return reservations_;
}

void ParcInformatique::ajouterReservationRestauree(
std::shared_ptr<Reservation> reservation
) {
if (!reservation) {
throw std::invalid_argument(
"Impossible de restaurer une reservation vide."
);
}

for (const auto& existante : reservations_) {
    if (existante && existante->getId() == reservation->getId()) {
        throw std::invalid_argument(
            "Identifiant de reservation deja existant."
        );
    }
}

reservations_.push_back(std::move(reservation));

}

}