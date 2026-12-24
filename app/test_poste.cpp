#include "uincampus/poste.hpp"
#include <iostream>

int main() {

uin::Poste ordinateur("POSTE-001", "HP", "EliteBook");

 
    std::cout << "Identifiant : " << ordinateur.getId() << '\n';
    std::cout << "Marque : " << ordinateur.getMarque() << '\n';
    std::cout << "Modele : " << ordinateur.getModele() << '\n';
    std::cout << "Etat initial : " << static_cast<int>(ordinateur.getEtat()) << '\n';

    ordinateur.changerEtat(uin::EtatPoste::EnPanne);

    std::cout <<"Nouvel etat : " << static_cast<int>(ordinateur.getEtat()) << '\n';
    
return 0;

}