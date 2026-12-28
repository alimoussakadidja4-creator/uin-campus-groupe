#include "uincampus/creneau.hpp"

#include <stdexcept>
#include <utility>
#include <cctype>

namespace uin {

    creneau::creneau(
        std::string date,
        std::string heureDebut,
        std::string heureFin
    )
        : date_(std::move(date)),

    heureDebut_(std::move(heureDebut)),
        heureFin_(std::move(heureFin))

    {
        if (heureDebut_ >= heureFin_) {
            throw std::invalid_argument("L'heure de debut doit preceder l'heure de la fin."
            ); 
        }

         if (!heureValide(heureDebut_) || ! heureValide(heureFin_)) {
            throw
            std::invalid_argument("Format d'heure invalide.");
        } 

        if (!dateValide(date_)) {
            throw std::invalid_argument("Date invalide.");
        }
    }

    std::string creneau::getDate() const
    {
        return date_;
    }

    std::string creneau::getHeureDebut() const {
        return heureDebut_;
    }

    std::string creneau::getHeureFin() const {
        return heureFin_;
    }

   bool creneau::heureValide(const std::string& heure) const {

        if (heure.size() != 5 || heure[2] != ':') {
            return false;
        }

        if (!std::isdigit(heure[0]) ||
            !std::isdigit(heure[1]) ||
            !std::isdigit(heure[3]) ||
            !std::isdigit(heure[4])) {
                return false;
            }

        int heures =
        std::stoi(heure.substr(0, 2));
        int minutes =
        std::stoi(heure.substr(3, 2));

        return heures >= 0 && heures <= 
        23
        && minutes >= 0 && minutes <= 
        59;
}

bool creneau::dateValide(const std::string& date) const {
    if (date.size() != 10 || date[2] != '/' || date[5] != '/') {
        return false;
    }

    for(int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) {
            continue;
        }

        if (!std::isdigit(date[i])) {
            return false;
        }
    }

    int jour = 
    std::stoi(date.substr(0, 2));
    int mois =
    std::stoi(date.substr(3, 2));
    int annee =
    std::stoi(date.substr(6, 4));

    if (annee < 1 || mois < 1 || mois > 12) {
        return false;
    }

    int joursParMois[] = {
        31, 28,31, 30, 31, 30, 31, 31, 30, 31, 30, 31
    };

    bool bissextile =
    (annee % 400 == 0) ||
    (annee % 4 == 0 && annee % 100 != 0);

    if (bissextile) {
        joursParMois[1] = 29;
    }

    return jour >= 1 && jour <= joursParMois[mois - 1];

}

}
