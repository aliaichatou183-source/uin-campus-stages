#pragma once

#include "uincampus/stages/commun/types.hpp"

#include <string>

namespace uin::stages {

// [Membre 3] Salle où peuvent se tenir des soutenances.
// Invariants : identifiant (généré par le système, ex. SAL-001) et nom (ex. « Amphi 1 ») non vides.
class Salle {
  public:
    /// @throws DonneeInvalide si l'identifiant ou le nom est vide.
    Salle(Identifiant id, std::string nom);

    [[nodiscard]] const Identifiant &id() const noexcept {
        return id_;
    }

    [[nodiscard]] const std::string &nom() const noexcept {
        return nom_;
    }

  private:
    Identifiant id_;
    std::string nom_;
};

} // namespace uin::stages
