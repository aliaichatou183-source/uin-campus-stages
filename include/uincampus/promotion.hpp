
#pragma once

#include "uincampus/etudiant.hpp"

#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

namespace uin {

/// Ensemble des étudiants d'une promotion.
/// Invariants : nom non vide ; matricules uniques.
class Promotion {
  public:
    /// @throws std::invalid_argument si le nom est vide
    explicit Promotion(std::string nom);

    [[nodiscard]] const std::string &nom() const {
        return nom_;
    }

    [[nodiscard]] std::size_t effectif() const {
        return etudiants_.size();
    }

    [[nodiscard]] const std::vector<Etudiant> &etudiants() const {
        return etudiants_;
    }

    /// Inscrit un étudiant dans la promotion (paramètre puits).
    /// Garantie : forte.
    /// @throws CapaciteAtteinte si l’effectif maximal est atteint.
    /// @throws ConflitDonnees si le matricule est déjà inscrit.
    void inscrire(Etudiant etudiant);

    [[nodiscard]] bool estInscrit(std::string_view matricule) const;

    /// Renvoie l'étudiant trouvé ou nullptr.
    [[nodiscard]] const Etudiant *chercher(std::string_view matricule) const;

    /// Retire et renvoie un étudiant.
    /// Garantie : forte.
    /// @throws std::out_of_range si le matricule est inconnu.
    [[nodiscard]] Etudiant retirer(std::string_view matricule);

    static constexpr std::size_t effectifMax = 200;

    /// Classement par moyenne décroissante.

    struct LigneClassement {
        int rang;
        const Etudiant *etudiant;
    };

    [[nodiscard]] std::vector<LigneClassement> classement() const;

  private:
    std::string nom_;
    std::vector<Etudiant> etudiants_;
};

} // namespace uin
