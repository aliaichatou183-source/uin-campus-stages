#pragma once

#include "uincampus/stages/commun/types.hpp"

#include <string>

namespace uin::stages {

// [Membre 1] Structure qui accueille des étudiants en stage.
// Invariants : identifiant et nom non vides (l'adresse et le secteur peuvent être vides).
class Organisme {
  public:
    /// @throws DonneeInvalide si l'identifiant ou le nom est vide.
    Organisme(Identifiant id, std::string nom, std::string adresse, std::string secteurActivite);

    [[nodiscard]] const Identifiant &id() const noexcept {
        return id_;
    }

    [[nodiscard]] const std::string &nom() const noexcept {
        return nom_;
    }

    [[nodiscard]] const std::string &adresse() const noexcept {
        return adresse_;
    }

    [[nodiscard]] const std::string &secteurActivite() const noexcept {
        return secteurActivite_;
    }

    void modifierCoordonnees(std::string adresse);

  private:
    Identifiant id_;
    std::string nom_;
    std::string adresse_;
    std::string secteurActivite_;
};

} // namespace uin::stages
