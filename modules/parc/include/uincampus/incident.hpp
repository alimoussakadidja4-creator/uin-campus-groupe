#pragma once

#include <string>
#include <vector>

namespace uin {

enum class EtatIncident {
    Signale,
    EnCours,
    Resolu
};

struct Intervention {
    std::string responsable;
    std::string description;
    std::string date;
};

class Incident {
private:
    std::string id_;
    std::string idPoste_;
    std::string description_;
    std::string dateSignalement_;
    EtatIncident etat_;
    std::vector<Intervention> historique_;

public:
    Incident(
        std::string id,
        std::string idPoste,
        std::string description,
        std::string dateSignalement
    );

    [[nodiscard]] const std::string& getId() const;
    [[nodiscard]] const std::string& getIdPoste() const;
    [[nodiscard]] const std::string& getDescription() const;
    [[nodiscard]] const std::string& getDateSignalement() const;
    [[nodiscard]] EtatIncident getEtat() const;

    [[nodiscard]] const std::vector<Intervention>&
    getHistorique() const;

    void commencer();

    void ajouterIntervention(Intervention intervention);

    void resoudre();
};

}
