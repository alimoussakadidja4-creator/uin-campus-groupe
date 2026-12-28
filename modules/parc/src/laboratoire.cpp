#include "uincampus/laboratoire.hpp"
#include <stdexcept>
#include <utility>
#include "uincampus/exceptions.hpp"

namespace uin {
    Laboratoire::Laboratoire(
    std::string id,
    std::string nom, 
    std::string localisation
)
    :id_(std::move(id)),
    nom_(std::move(nom)),

localisation_(std::move(localisation)
),
    postes_()

    {
        if (id_.empty() || nom_.empty() || localisation_.empty()) {

     throw std::invalid_argument( "L'identifiant, le nom et la localisation sont obligatoires.");
    }
    }
       

void Laboratoire::ajouterPoste(const Poste& poste) {
    if (contientPoste(poste.getId()))

    {
throw
    PosteDejaExistantException("Ce poste existe deja dans le laboratoire.");
    }

    postes_.push_back(poste);

}

std::string Laboratoire::getId() const {
    return id_;

}

std::string Laboratoire::getNom() const {
    return nom_;
}

std::string
Laboratoire::getLocalisation() const
{
    return localisation_;
}

std::size_t
Laboratoire::getNombrePostes() const

{
    return postes_.size();
}

const Poste* 
Laboratoire::trouverPoste(const IdPoste& id) const {
    for (const auto& poste : postes_) 
    {
        if (poste.getId() == id) {
            return &poste;
        }
    }
    return nullptr;
}

void Laboratoire::changerEtatPoste(
    const IdPoste& id,
    EtatPoste nouvelEtat
) {
    for (auto& poste : postes_) {
        if (poste.getId() == id) {
            poste.changerEtat(nouvelEtat);
            return;
        }
    }

    throw std::invalid_argument(
        "Poste introuvable dans ce laboratoire."
    );
}

bool Laboratoire::contientPoste(const IdPoste& id) const {
    return trouverPoste(id) != nullptr;
}

bool Laboratoire::possedeLogicielsRequis(
    const std::vector<std::string>& logicielsRequis
) const {
    for (const auto& poste : postes_) {
        for (const auto& logiciel : logicielsRequis) {
            if (!poste.possedeLogiciel(logiciel)) {
                return false;
            }
        }
    }

    return true;
}

Poste* Laboratoire::trouverPoste(const IdPoste& id) {
    for (auto& poste : postes_) {
        if (poste.getId() == id) {
            return &poste;
        }
    }
    return nullptr;
}

const std::vector<Poste>& Laboratoire::getPostes() const {
    return postes_;
}
}




    



