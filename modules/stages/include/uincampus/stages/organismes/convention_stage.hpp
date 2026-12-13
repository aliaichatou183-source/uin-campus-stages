#pragma once

#include "uincampus/stages/commun/date.hpp"
#include "uincampus/stages/commun/types.hpp"

#include <string>

namespace uin::stages {

// [Membre 1] Accord entre un étudiant, un organisme, son tuteur et l'encadrant universitaire.
// Invariants : identifiants, code de l'encadrant et sujet non vides ; la date de fin
// est strictement postérieure à la date de début.
// L'existence réelle des références (organisme, tuteur...) est vérifiée par GestionStages.
class ConventionStage {
  public:
    /// @throws DonneeInvalide si un champ est vide ou si dateFin <= dateDebut.
    ConventionStage(Identifiant id, MatriculeEtudiant matriculeEtudiant, Identifiant idOrganisme,
                    Identifiant idTuteur, CodeEnseignant codeEncadrant, Date dateDebut,
                    Date dateFin, std::string sujet);

    [[nodiscard]] const Identifiant &id() const noexcept {
        return id_;
    }

    [[nodiscard]] const MatriculeEtudiant &matriculeEtudiant() const noexcept {
        return matriculeEtudiant_;
    }

    [[nodiscard]] const Identifiant &idOrganisme() const noexcept {
        return idOrganisme_;
    }

    [[nodiscard]] const Identifiant &idTuteur() const noexcept {
        return idTuteur_;
    }

    [[nodiscard]] const CodeEnseignant &codeEncadrant() const noexcept {
        return codeEncadrant_;
    }

    [[nodiscard]] const Date &dateDebut() const noexcept {
        return dateDebut_;
    }

    [[nodiscard]] const Date &dateFin() const noexcept {
        return dateFin_;
    }

    [[nodiscard]] const std::string &sujet() const noexcept {
        return sujet_;
    }

  private:
    Identifiant id_;
    MatriculeEtudiant matriculeEtudiant_;
    Identifiant idOrganisme_;
    Identifiant idTuteur_;
    CodeEnseignant codeEncadrant_;
    Date dateDebut_;
    Date dateFin_;
    std::string sujet_;
};

} // namespace uin::stages
