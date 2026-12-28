#pragma once
#include <string>

namespace uin {
    class creneau {
        private:
        std::string date_;
        std::string heureDebut_;
        std::string heureFin_;
        [[nodiscard]] bool heureValide(const std::string& heure) const;
        [[nodiscard]] bool dateValide(const std::string& date) const;

        public:
        creneau(
            std::string date,
            std::string heureDebut,
            std::string heureFin
        );

        [[nodiscard]] std::string getDate() const;
        [[nodiscard]] std::string getHeureDebut() const;
        [[nodiscard]] std::string getHeureFin() const;
    };
}