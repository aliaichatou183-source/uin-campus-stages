#pragma once

#include "uincampus/ue.hpp"

#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace uin {

/// Programme d'un semestre.
/// Invariants : libellé non vide ; codes d'UE uniques.
class Semestre {
  public:
    explicit Semestre(std::string libelle);

    [[nodiscard]] const std::string &libelle() const {
        return libelle_;
    }

    /// Ajoute une UE et renvoie le pointeur partagé.
    /// Garantie forte : en cas d'échec, le semestre reste inchangé.
    std::shared_ptr<const UE> ajouterUE(UE ue);

    /// Recherche une UE par son code.
    [[nodiscard]] std::shared_ptr<const UE> chercher(std::string_view code) const;

    [[nodiscard]] std::span<const std::shared_ptr<const UE>> ues() const {
        return ues_;
    }

    [[nodiscard]] int totalCredits() const;

  private:
    std::string libelle_;
    std::vector<std::shared_ptr<const UE>> ues_;
};

} // namespace uin
