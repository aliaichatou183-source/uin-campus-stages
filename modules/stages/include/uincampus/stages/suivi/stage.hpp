#pragma once

#include "uincampus/stages/commun/types.hpp"
#include "uincampus/stages/suivi/etat_stage.hpp"

#include <string>

namespace uin::stages {

// [Membre 2] Dossier de suivi d'un stage effectué par un étudiant.
// Invariants : identifiants et intitulé non vides ; l'état ne peut que progresser d'un cran
// à la fois (voir transitionAutorisee) ; un stage naît à l'état « Proposé ».
class Stage {
  public:
    /// Nouveau stage, à l'état « Proposé ».
    /// @throws DonneeInvalide si un identifiant ou l'intitulé est vide.
    Stage(Identifiant id, MatriculeEtudiant matriculeEtudiant, Identifiant idConvention,
          std::string intitule);

    /// Reconstitue un stage déjà avancé (rechargement depuis un fichier).
    Stage(Identifiant id, MatriculeEtudiant matriculeEtudiant, Identifiant idConvention,
          std::string intitule, EtatStage etat);

    [[nodiscard]] const Identifiant &id() const noexcept {
        return id_;
    }

    [[nodiscard]] const MatriculeEtudiant &matriculeEtudiant() const noexcept {
        return matriculeEtudiant_;
    }

    [[nodiscard]] const Identifiant &idConvention() const noexcept {
        return idConvention_;
    }

    [[nodiscard]] const std::string &intitule() const noexcept {
        return intitule_;
    }

    [[nodiscard]] EtatStage etat() const noexcept {
        return etat_;
    }

    /// Garantie forte : l'état est inchangé si la transition est refusée.
    /// @throws TransitionStageInterdite si `nouvelEtat` n'est pas le successeur immédiat.
    void changerEtat(EtatStage nouvelEtat);

  private:
    Identifiant id_;
    MatriculeEtudiant matriculeEtudiant_;
    Identifiant idConvention_;
    std::string intitule_;
    EtatStage etat_;
};

} // namespace uin::stages
