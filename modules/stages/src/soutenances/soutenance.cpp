#include "uincampus/stages/soutenances/soutenance.hpp"

#include <utility>

namespace uin::stages {

Soutenance::Soutenance(Identifiant id, Identifiant idStage, Date date, Heure heureDebut,
                       unsigned dureeMinutes, Identifiant idSalle, Jury jury)
    : id_{std::move(id)}, idStage_{std::move(idStage)}, date_{date}, heureDebut_{heureDebut},
      dureeMinutes_{dureeMinutes}, idSalle_{std::move(idSalle)}, jury_{std::move(jury)} {

    // TODO : Membre 3
    // Implémenter les validations des données de la soutenance.
    // Les identifiants (soutenance, stage, salle) ne doivent pas être vides.
    // La durée doit être comprise entre 1 et dureeMaxMinutes.
    // La soutenance doit se terminer strictement avant minuit.
    // Signaler une donnée incorrecte par une exception métier (voir soutenance.hpp).
}

Heure Soutenance::heureFin() const {

    // TODO : Membre 3
    // Calculer l'heure de fin de la soutenance (heure de début + durée).

    return Heure{"00:00"}; // valeur provisoire neutre
}

bool Soutenance::chevauche([[maybe_unused]] const Soutenance &autre) const noexcept {

    // TODO : Membre 3
    // Indiquer si cette soutenance chevauche l'autre (même jour, créneaux qui se recoupent).
    // Deux soutenances qui s'enchaînent sans pause ne se chevauchent pas.

    return false; // valeur provisoire neutre
}

bool Soutenance::chevauche([[maybe_unused]] const Date &date,
                           [[maybe_unused]] const Heure &heureDebut,
                           [[maybe_unused]] unsigned dureeMinutes) const noexcept {

    // TODO : Membre 3
    // Indiquer si cette soutenance recoupe le créneau donné (date, heure de début, durée).
    // Même jour et intervalles [début, fin[ qui se recoupent.

    return false; // valeur provisoire neutre
}

} // namespace uin::stages
