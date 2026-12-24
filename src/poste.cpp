#include "uincampus/poste.hpp"
#include <utility> 
#include <stdexcept>
#include <algorithm>

namespace uin {
Poste::Poste(IdPoste id, std::string marque, std::string modele)

    : id_(std::move(id)),
    marque_(std::move(marque)),
    modele_(std::move(modele)),
    etat_(EtatPoste::Disponible)
{
    if (id_.empty() || marque_.empty() || modele_.empty()) {
        throw std::invalid_argument("L'identifiant, la marque et le modele sont obligatoires.");
    }
}

 IdPoste Poste::getId() const {
    return id_;
}    

std::string Poste::getMarque() const

{
    return marque_;
}

std::string Poste::getModele() const

{
    return modele_;
}

    EtatPoste Poste::getEtat() const 
{
    return etat_;
}

void Poste::changerEtat(EtatPoste nouvelEtat) 
{
    etat_ = nouvelEtat;
}
    void Poste::installerLogiciel(const std::string& logiciel) {
    if (logiciel.empty()) {
        throw std::invalid_argument(
            "Le nom du logiciel est obligatoire."
        );
    }

    if (!possedeLogiciel(logiciel)) {
        logiciels_.push_back(logiciel);
    }
}

bool Poste::possedeLogiciel(const std::string& logiciel) const {
    return std::find(
        logiciels_.begin(),
        logiciels_.end(),
        logiciel
    ) != logiciels_.end();
}

const std::vector<std::string>& Poste::getLogiciels() const {
    return logiciels_;
}

}