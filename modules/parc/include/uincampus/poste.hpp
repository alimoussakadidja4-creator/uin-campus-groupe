#pragma once

#include <string>
#include <vector>

namespace uin {

    enum class EtatPoste {
        Disponible, 
        Occupe,
        EnPanne,
        EnMaintenance
    };

    using IdPoste = std::string; 

    class Poste {
    private:
    IdPoste id_;
    std::string marque_;
    std::string modele_;
    EtatPoste etat_;
    std::vector<std::string> logiciels_;

    public:
        Poste(IdPoste id, std::string marque, std::string modele);
        [[nodiscard]] IdPoste getId() const;
        [[nodiscard]] std::string getMarque() const;
        [[nodiscard]] std::string getModele() const;
        [[nodiscard]] EtatPoste getEtat() const;

        void changerEtat(EtatPoste nouvelEtat);

void installerLogiciel(const std::string& logiciel);

[[nodiscard]] bool possedeLogiciel(
    const std::string& logiciel
) const;

[[nodiscard]] const std::vector<std::string>&
getLogiciels() const;
    }; 

}

