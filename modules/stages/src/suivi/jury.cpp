#include "uincampus/stages/suivi/jury.hpp"

#include "uincampus/stages/commun/erreurs.hpp"
#include "uincampus/stages/commun/validation.hpp"

#include <format>
#include <utility>

namespace uin::stages {

std::string_view libelle(RoleJury role) noexcept {
    switch (role) {
    case RoleJury::President:
        return "Président";
    case RoleJury::Rapporteur:
        return "Rapporteur";
    case RoleJury::Encadrant:
        return "Encadrant";
    }
    return "Rôle inconnu";
}

namespace {

void verifierRole(const MembreJury &membre, RoleJury attendu) {
    if (membre.role != attendu) {
        throw JuryInvalide{std::format("Le membre « {} » devrait avoir le rôle {}, pas {}",
                                       membre.codeEnseignant, libelle(attendu),
                                       libelle(membre.role))};
    }
    if (membre.codeEnseignant.find_first_not_of(" \t") == std::string::npos) {
        throw JuryInvalide{std::format("Le code du membre {} est obligatoire", libelle(attendu))};
    }
}

void verifierDistincts(const MembreJury &a, const MembreJury &b) {
    if (a.codeEnseignant == b.codeEnseignant) {
        throw JuryInvalide{std::format("Conflit d'intérêts : « {} » est à la fois {} et {}",
                                       a.codeEnseignant, libelle(a.role), libelle(b.role))};
    }
}

} // namespace

Jury::Jury(Identifiant id, MembreJury president, MembreJury rapporteur, MembreJury encadrant,
           uin::Grade gradeMinimalPresident)
    : id_{std::move(id)}, president_{std::move(president)}, rapporteur_{std::move(rapporteur)},
      encadrant_{std::move(encadrant)}, gradeMinimalPresident_{gradeMinimalPresident} {
    exigerNonVide(id_, "L'identifiant du jury");
    verifierRole(president_, RoleJury::President);
    verifierRole(rapporteur_, RoleJury::Rapporteur);
    verifierRole(encadrant_, RoleJury::Encadrant);

    verifierDistincts(president_, rapporteur_);
    verifierDistincts(president_, encadrant_);
    verifierDistincts(rapporteur_, encadrant_);

    if (president_.grade < gradeMinimalPresident_) {
        throw JuryInvalide{std::format("Le président « {} » a le grade « {} » ; grade minimal "
                                       "exigé : « {} »",
                                       president_.codeEnseignant, uin::libelle(president_.grade),
                                       uin::libelle(gradeMinimalPresident_))};
    }
}

std::vector<MembreJury> Jury::membres() const {
    return {president_, rapporteur_, encadrant_};
}

bool Jury::contient(std::string_view codeEnseignant) const noexcept {
    return president_.codeEnseignant == codeEnseignant ||
           rapporteur_.codeEnseignant == codeEnseignant ||
           encadrant_.codeEnseignant == codeEnseignant;
}

} // namespace uin::stages
