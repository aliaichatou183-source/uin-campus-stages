#pragma once

#include "uincampus/stages/commun/date.hpp"
#include "uincampus/stages/commun/types.hpp"
#include "uincampus/stages/suivi/jury.hpp"

#include <string>

namespace uin::stages {

// [Membre 3] Soutenance planifiée pour un stage : date, créneau, salle et jury.
// Invariants : identifiants (soutenance, stage, salle) non vides ; durée comprise entre 1 et 480
// minutes ; le créneau se termine strictement avant minuit. Deux soutenances « se chevauchent » si
// elles ont lieu le même jour et que leurs intervalles [début, fin[ se recoupent (enchaîner l'une
// après l'autre sans pause n'est pas un chevauchement).
class Soutenance {
  public:
    static constexpr unsigned dureeMaxMinutes = 480;

    /// @throws DonneeInvalide si un invariant n'est pas respecté.
    Soutenance(Identifiant id, Identifiant idStage, Date date, Heure heureDebut,
               unsigned dureeMinutes, Identifiant idSalle, Jury jury);

    [[nodiscard]] const Identifiant &id() const noexcept {
        return id_;
    }

    [[nodiscard]] const Identifiant &idStage() const noexcept {
        return idStage_;
    }

    [[nodiscard]] const Date &date() const noexcept {
        return date_;
    }

    [[nodiscard]] const Heure &heureDebut() const noexcept {
        return heureDebut_;
    }

    [[nodiscard]] unsigned dureeMinutes() const noexcept {
        return dureeMinutes_;
    }

    [[nodiscard]] const Identifiant &idSalle() const noexcept {
        return idSalle_;
    }

    [[nodiscard]] const Jury &jury() const noexcept {
        return jury_;
    }

    /// Heure de fin (exclue du créneau).
    [[nodiscard]] Heure heureFin() const;

    /// Vrai si les deux soutenances ont lieu le même jour sur des créneaux qui se recoupent.
    [[nodiscard]] bool chevauche(const Soutenance &autre) const noexcept;

    /// Vrai si cette soutenance recoupe le créneau (date, heure de début, durée) donné.
    [[nodiscard]] bool chevauche(const Date &date, const Heure &heureDebut,
                                 unsigned dureeMinutes) const noexcept;

  private:
    Identifiant id_;
    Identifiant idStage_;
    Date date_;
    Heure heureDebut_;
    unsigned dureeMinutes_;
    Identifiant idSalle_;
    Jury jury_;
};

} // namespace uin::stages
