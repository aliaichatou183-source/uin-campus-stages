#pragma once

#include "uincampus/stages/commun/types.hpp"

#include <string>

namespace uin::stages {

// [Membre 1] Proposition de stage publiée par un organisme.
// Invariants : identifiant, organisme et intitulé non vides ; durée strictement positive.
class OffreStage {
  public:
    /// @throws DonneeInvalide si un champ obligatoire est vide ou si la durée est nulle.
    OffreStage(Identifiant id, Identifiant idOrganisme, std::string intitule,
               std::string description, unsigned dureeSemaines);

    [[nodiscard]] const Identifiant &id() const noexcept {
        return id_;
    }

    [[nodiscard]] const Identifiant &idOrganisme() const noexcept {
        return idOrganisme_;
    }

    [[nodiscard]] const std::string &intitule() const noexcept {
        return intitule_;
    }

    [[nodiscard]] const std::string &description() const noexcept {
        return description_;
    }

    [[nodiscard]] unsigned dureeSemaines() const noexcept {
        return dureeSemaines_;
    }

    void modifierDescription(std::string description);

  private:
    Identifiant id_;
    Identifiant idOrganisme_;
    std::string intitule_;
    std::string description_;
    unsigned dureeSemaines_;
};

} // namespace uin::stages
