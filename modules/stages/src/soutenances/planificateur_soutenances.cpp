#include "uincampus/stages/soutenances/planificateur_soutenances.hpp"
#include "uincampus/stages/commun/erreurs.hpp"
#include "uincampus/stages/commun/identifiants.hpp"
#include "uincampus/stages/commun/validation.hpp"

#include <algorithm>
#include <ranges>
#include <utility>

namespace uin::stages {

namespace {

bool avant(const Soutenance &a, const Soutenance &b) {
    if (a.date() != b.date()) {
        return a.date() < b.date();
    }
    return a.heureDebut().minutes() < b.heureDebut().minutes();
}

} // namespace

// ---- Salles ----

Identifiant PlanificateurSoutenances::declarerSalle(std::string nom) {
    exigerNonVide(nom, "nom de la salle");
    Identifiant id = prochainIdentifiant(prefixe::salle, std::views::keys(salles_));
    ajouterSalle(Salle{id, std::move(nom)});
    return id;
}

void PlanificateurSoutenances::ajouterSalle(Salle salle) {
    if (salleConnue(salle.id())) {
        throw uin::ConflitDonnees("Identifiant de salle déjà utilisé");
    }
    for (const auto &[id, existante] : salles_) {
        if (existante.nom() == salle.nom()) {
            throw uin::ConflitDonnees("Nom de salle déjà utilisé");
        }
    }
    Identifiant id = salle.id();
    salles_.emplace(std::move(id), std::move(salle));
}

bool PlanificateurSoutenances::salleConnue(std::string_view idSalle) const {
    return salles_.contains(idSalle);
}

std::vector<Salle> PlanificateurSoutenances::sallesDisponibles(const Date &date,
                                                               const Heure &heureDebut,
                                                               unsigned dureeMinutes) const {
    std::vector<Salle> resultat;
    for (const auto &[id, salle] : salles_) {
        const bool occupee = std::ranges::any_of(soutenances_, [&](const Soutenance &s) {
            return s.idSalle() == salle.id() && s.chevauche(date, heureDebut, dureeMinutes);
        });
        if (!occupee) {
            resultat.push_back(salle);
        }
    }
    return resultat;
}

// ---- Soutenances ----

Identifiant PlanificateurSoutenances::prochainIdSoutenance() const {
    return prochainIdentifiant(
        prefixe::soutenance,
        soutenances_ | std::views::transform([](const Soutenance &s) { return s.id(); }));
}

void PlanificateurSoutenances::planifier(const Soutenance &soutenance) {
    if (chercher(soutenance.id())) {
        throw uin::ConflitDonnees("Identifiant de soutenance déjà utilisé");
    }
    if (soutenanceDuStage(soutenance.idStage())) {
        throw uin::ConflitDonnees("Stage déjà planifié");
    }
    if (!salleConnue(soutenance.idSalle())) {
        throw DonneeInvalide("Salle inconnue");
    }
    if (!salleDisponible(soutenance)) {
        throw ConflitSoutenance("Salle déjà occupée");
    }
    if (!juryDisponible(soutenance)) {
        throw ConflitSoutenance("Membre du jury déjà occupé");
    }
    soutenances_.push_back(soutenance);
}

void PlanificateurSoutenances::annuler(std::string_view idSoutenance) {
    const auto retirees = std::erase_if(
        soutenances_, [&](const Soutenance &s) { return s.id() == idSoutenance; });
    if (retirees == 0) {
        throw EntiteIntrouvable("Soutenance inconnue");
    }
}

std::optional<Soutenance>
PlanificateurSoutenances::chercher(std::string_view idSoutenance) const {
    for (const auto &s : soutenances_) {
        if (s.id() == idSoutenance) {
            return s;
        }
    }
    return std::nullopt;
}

std::optional<Soutenance>
PlanificateurSoutenances::soutenanceDuStage(std::string_view idStage) const {
    for (const auto &s : soutenances_) {
        if (s.idStage() == idStage) {
            return s;
        }
    }
    return std::nullopt;
}

std::vector<Soutenance>
PlanificateurSoutenances::agendaSalle(std::string_view idSalle) const {
    std::vector<Soutenance> resultat;
    for (const auto &s : soutenances_) {
        if (s.idSalle() == idSalle) {
            resultat.push_back(s);
        }
    }
    std::ranges::sort(resultat, avant);
    return resultat;
}

std::vector<Soutenance>
PlanificateurSoutenances::agendaMembre(std::string_view codeEnseignant) const {
    std::vector<Soutenance> resultat;
    for (const auto &s : soutenances_) {
        if (s.jury().contient(codeEnseignant)) {
            resultat.push_back(s);
        }
    }
    std::ranges::sort(resultat, avant);
    return resultat;
}

bool PlanificateurSoutenances::salleDisponible(const Soutenance &candidate) const {
    return std::ranges::none_of(soutenances_, [&](const Soutenance &s) {
        return s.idSalle() == candidate.idSalle() && s.chevauche(candidate);
    });
}

bool PlanificateurSoutenances::juryDisponible(const Soutenance &candidate) const {
    return std::ranges::none_of(soutenances_, [&](const Soutenance &s) {
        return s.chevauche(candidate) &&
               std::ranges::any_of(candidate.jury().membres(), [&](const MembreJury &m) {
                   return s.jury().contient(m.codeEnseignant);
               });
    });
}

} // namespace uin::stages
