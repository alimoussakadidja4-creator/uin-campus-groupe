#include "uincampus/creneau.hpp"

#include <iostream>
#include <stdexcept>

int main() {

    try {
            uin::creneau c4("20/12/2026", "25:90", "10:00");
            std::cout << "Heure invalide acceptee.\n";

        } catch (const std::invalid_argument& erreur) {
            std::cout << "Erreur heure : " << erreur.what() << '\n';
        }

        try {
            uin::creneau c5("20/12/2026", "10:00", "08:00");
            std::cout << "Intervalle incorrect accepte. \n";
        } catch (const std::invalid_argument& erreur) {
            std::cout << "Erreur intervalle : << erreur.what() << '\n";
        }
    
    try {
        uin::creneau c1(
            "20/12/2026",
            "08:00",
            "10:00"
        );
        std::cout << "Date valide acceptee. \n";
    } catch (const
    std::invalid_argument& erreur) {
        std::cout << "Erreur : " << erreur.what() << '\n';
    }

    try {
        uin::creneau c2(
            "35/12/2026",
            "08:00",
            "10:00"
        );
         std::cout << "Deuxieme date acceptee. \n";
    } catch (const
    std::invalid_argument& erreur) {

        std::cout << "Erreur : " << erreur.what() << '\n';

        try {
        uin::creneau c3(
            "29/02/2024",
            "08:00",
            "10:00"
        );
         std::cout << "Date bissextile acceptee. \n";
    } catch (const
    std::invalid_argument& erreur) {
        std::cout << "Erreur : " << erreur.what() << '\n';

    }
        

    return 0;

}
}
     
        

    