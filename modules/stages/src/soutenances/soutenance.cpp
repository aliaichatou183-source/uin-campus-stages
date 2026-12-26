#include "uincampus/stages/soutenances/soutenance.hpp"
#include "uincampus/stages/commun/validation.hpp"
#include "uincampus/stages/commun/erreurs.hpp"

#include <utility>

namespace uin::stages {

Soutenance::Soutenance(Identifiant id, Identifiant idStage, Date date, Heure heureDebut,
                       unsigned dureeMinutes, Identifiant idSalle, Jury jury)
    : id_{std::move(id)}, idStage_{std::move(idStage)}, date_{date}, heureDebut_{heureDebut},
      dureeMinutes_{dureeMinutes}, idSalle_{std::move(idSalle)}, jury_{std::move(jury)} {
    exigerNonVide(id_, "identifiant de la soutenance");
    exigerNonVide(idStage_, "identifiant du stage");
    exigerNonVide(idSalle_, "identifiant de la salle");
    if (dureeMinutes_ == 0 || dureeMinutes_ > dureeMaxMinutes) {
        throw DonneeInvalide("Durée de soutenance invalide");
    }
    if (heureDebut_.minutes() + dureeMinutes_ >= Heure::minutesParJour) {
        throw DonneeInvalide("La soutenance doit finir avant minuit");
    }
}

Heure Soutenance::heureFin() const {
    return Heure::depuisMinutes(heureDebut_.minutes() + dureeMinutes_);
}

bool Soutenance::chevauche(const Soutenance &autre) const noexcept {
    return chevauche(autre.date_, autre.heureDebut_, autre.dureeMinutes_);
}

bool Soutenance::chevauche(const Date &date, const Heure &heureDebut,
                           unsigned dureeMinutes) const noexcept {
    if (date_ != date) {
        return false;
    }
    const auto debut = heureDebut_.minutes();
    const auto fin = debut + dureeMinutes_;
    const auto debutAutre = heureDebut.minutes();
    const auto finAutre = debutAutre + dureeMinutes;
    return debut < finAutre && debutAutre < fin;
}

} // namespace uin::stages
