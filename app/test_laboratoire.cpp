#include "uincampus/laboratoire.hpp"
#include "uincampus/exceptions.hpp"
#include <iostream>
#include <stdexcept>


int main() {
    // Creation du laboratoire
    uin::Laboratoire lab(
        "LAB-001",
        "Informatique",
        "Bloc A"
    );

    // Creation de trois ordinateurs
    uin::Poste poste1("POSTE-001", "HP", "EliteBook");

    uin::Poste poste2("POSTE-002", "Dell", "Latitude");

    uin::Poste poste3("POSTE-003", "Lenovo", "ThinkPad");

 // Installation des logiciels
poste1.installerLogiciel("Python");
poste1.installerLogiciel("Code::Blocks");

poste2.installerLogiciel("Python");
poste2.installerLogiciel("Code::Blocks");

poste3.installerLogiciel("Python");
poste3.installerLogiciel("Code::Blocks");


    // Ajout des ordinateurs au laboratoire
    lab.ajouterPoste(poste1);
    lab.ajouterPoste(poste2);
    lab.ajouterPoste(poste3);

    try { 
        uin::Poste poste4("POSTE-001", "Lenovo", "ThinkPad");
        lab.ajouterPoste(poste4);
    } catch (const uin::PosteDejaExistantException&erreur) {
        std::cout << "Exception personnalisee : " << erreur.what() << '\n';
    }
    
    // Afficher des informations
    std::cout << "Laboratoire : " << lab.getNom() << '\n';
    std::cout << "Identifiant : " << lab.getId() << '\n';
    std::cout << "Localisation : " << lab.getLocalisation() << '\n';
    std::cout << "Nombre de postes : " << lab.getNombrePostes() << '\n';

    // Test LAB-04 : verification des logiciels requis
std::vector<std::string> logicielsRequis = {
    "Python",
    "Code::Blocks"
};

if (lab.possedeLogicielsRequis(logicielsRequis)) {
    std::cout << "LAB-04 : Tous les postes possedent les logiciels requis.\n";
} else {
    std::cout << "LAB-04 : Certains logiciels requis sont absents.\n";
}

// Test negatif : logiciel absent
std::vector<std::string> logicielsManquants = {
    "Python",
    "Code::Blocks",
    "Java"
};

if (!lab.possedeLogicielsRequis(logicielsManquants)) {
    std::cout << "LAB-04 : Test reussi, logiciel manquant detecte.\n";
} else {
    std::cout << "LAB-04 : Erreur, logiciel manquant non detecte.\n";
}

    // Recherche d'un poste
    const uin::Poste* resultat = lab.trouverPoste("Poste-002");

    if (resultat != nullptr) {
        std::cout << "Poste trouve : " << resultat->getMarque() << '\n';
        
        std::cout << "Modele : " << resultat->getModele() << '\n';  
    }
    else {
        std::cout << "Poste introuvable !\n";
    }

    // verification d l'existance d'un poste 
    bool existe = lab.contientPoste("POSTE-005");
    const uin::Poste* posteIntrouvable = lab.trouverPoste("POSTE-005");

    if (posteIntrouvable == nullptr) {
        std::cout <<"Recherche : poste introuvable, comportement correct. \n";
        
    }

    // Test de l'identifiant vide
    try {
        uin::Laboratoire mauvaisLab(
            "LAB-001", "", "Bloc A"
        );
    } catch (const std::invalid_argument& erreur) {
        std::cout <<"Erreur detectee : " << erreur.what() << '\n';
    }
    return 0;


}