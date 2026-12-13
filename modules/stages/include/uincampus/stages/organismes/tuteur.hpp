#pragma once

#include "uincampus/personne.hpp"
#include "uincampus/stages/commun/types.hpp"

#include <string>
#include <string_view>

namespace uin::stages {

// [Membre 1] Professionnel de l'organisme chargé du suivi du stagiaire.
// Spécialise la classe abstraite uin::Personne du noyau (nom, prénom, nomComplet) :
// il n'y a donc aucune duplication de l'état civil.
// Invariants : identifiant, nom, prénom, fonction et organisme non vides.
class Tuteur final : public uin::Personne {
  public:
    /// @throws DonneeInvalide si un champ est vide.
    Tuteur(Identifiant id, std::string nom, std::string prenom, std::string fonction,
           Identifiant idOrganisme);

    [[nodiscard]] std::string_view statut() const override {
        return "Tuteur d'organisme";
    }

    [[nodiscard]] const Identifiant &id() const noexcept {
        return id_;
    }

    [[nodiscard]] const std::string &fonction() const noexcept {
        return fonction_;
    }

    [[nodiscard]] const Identifiant &idOrganisme() const noexcept {
        return idOrganisme_;
    }

  private:
    Identifiant id_;
    std::string fonction_;
    Identifiant idOrganisme_;
};

} // namespace uin::stages
