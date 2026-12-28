#pragma once

#include "uincampus/poste.hpp"

#include <string>
#include <vector>
#include <cstddef>

namespace uin {

class Laboratoire {
private:
std::string id_;
std::string nom_;
std::string localisation_;
std::vector<Poste> postes_;

public:
Laboratoire(
std::string id,
std::string nom,
std::string localisation
);

void ajouterPoste(const Poste& poste);

[[nodiscard]] std::string getId() const;
[[nodiscard]] std::string getNom() const;
[[nodiscard]] std::string getLocalisation() const;

[[nodiscard]] std::size_t getNombrePostes() const;

[[nodiscard]] const Poste* trouverPoste(
    const IdPoste& id
) const;

[[nodiscard]] Poste* trouverPoste(
    const IdPoste& id
);

void changerEtatPoste(
    const IdPoste& id,
    EtatPoste nouvelEtat
);

[[nodiscard]] bool contientPoste(
    const IdPoste& id
) const;

[[nodiscard]] bool possedeLogicielsRequis(
    const std::vector<std::string>& logicielsRequis
) const;

[[nodiscard]] const std::vector<Poste>& getPostes() const;

};

}