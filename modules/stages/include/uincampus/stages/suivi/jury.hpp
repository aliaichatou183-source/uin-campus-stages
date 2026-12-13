#pragma once

#include "uincampus/enseignant.hpp"
#include "uincampus/stages/commun/types.hpp"

#include <string_view>
#include <vector>

namespace uin::stages {

enum class RoleJury { President, Rapporteur, Encadrant };

[[nodiscard]] std::string_view libelle(RoleJury role) noexcept;

struct MembreJury {
    CodeEnseignant codeEnseignant;
    RoleJury role;
    uin::Grade grade;
};

// [Membre 2] Jury d'une soutenance : un président, un rapporteur et un encadrant.
// Invariants (vérifiés à la construction) :
//  - l'identifiant (généré par le système, ex. JUR-001) n'est pas vide ;
//  - chaque membre occupe le rôle de sa position (président, rapporteur, encadrant) ;
//  - les trois codes sont renseignés et distincts (pas de conflit d'intérêts : une même
//    personne ne cumule pas deux rôles) ;
//  - le grade du président est au moins égal au grade minimal exigé.
// Le lien « l'encadrant du jury est celui de la convention » est contrôlé par GestionStages.
class Jury {
  public:
    /// @throws JuryInvalide si un invariant n'est pas respecté.
    Jury(Identifiant id, MembreJury president, MembreJury rapporteur, MembreJury encadrant,
         uin::Grade gradeMinimalPresident);

    [[nodiscard]] const Identifiant &id() const noexcept {
        return id_;
    }

    [[nodiscard]] const MembreJury &president() const noexcept {
        return president_;
    }

    [[nodiscard]] const MembreJury &rapporteur() const noexcept {
        return rapporteur_;
    }

    [[nodiscard]] const MembreJury &encadrant() const noexcept {
        return encadrant_;
    }

    [[nodiscard]] uin::Grade gradeMinimalPresident() const noexcept {
        return gradeMinimalPresident_;
    }

    [[nodiscard]] std::vector<MembreJury> membres() const;

    [[nodiscard]] bool contient(std::string_view codeEnseignant) const noexcept;

  private:
    Identifiant id_;
    MembreJury president_;
    MembreJury rapporteur_;
    MembreJury encadrant_;
    uin::Grade gradeMinimalPresident_;
};

} // namespace uin::stages
