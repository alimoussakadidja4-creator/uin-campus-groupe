#include "uincampus/creneau.hpp"

#include <iostream>
#include <stdexcept>

int main() {

    // Test 1 : heure invalide
    try {
        uin::creneau c4("20/12/2026", "25:90", "10:00");
        std::cout << "Heure invalide acceptee.\n";

    } catch (const std::invalid_argument& erreur) {
        std::cout << "Erreur heure : " << erreur.what() << '\n';
    }

    // Test 2 : intervalle incorrect
    try {
        uin::creneau c5("20/12/2026", "10:00", "08:00");
        std::cout << "Intervalle incorrect accepte.\n";

    } catch (const std::invalid_argument& erreur) {
        std::cout << "Erreur intervalle : " << erreur.what() << '\n';
    }

    // Test 3 : date valide
    try {
        uin::creneau c1(
            "20/12/2026",
            "08:00",
            "10:00"
        );

        std::cout << "Date valide acceptee.\n";

    } catch (const std::invalid_argument& erreur) {
        std::cout << "Erreur date valide : " << erreur.what() << '\n';
    }

    // Test 4 : date invalide
    try {
        uin::creneau c2(
            "35/12/2026",
            "08:00",
            "10:00"
        );

        std::cout << "Date invalide acceptee.\n";

    } catch (const std::invalid_argument& erreur) {
        std::cout << "Erreur date invalide : " << erreur.what() << '\n';
    }

    // Test 5 : date bissextile valide
    try {
        uin::creneau c3(
            "29/02/2024",
            "08:00",
            "10:00"
        );

        std::cout << "Date bissextile acceptee.\n";

    } catch (const std::invalid_argument& erreur) {
        std::cout << "Erreur date bissextile : " << erreur.what() << '\n';
    }

    return 0;
}