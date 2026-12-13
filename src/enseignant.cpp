
#include "uincampus/enseignant.hpp"

#include <algorithm>
#include <format>
#include <utility>

namespace uin {

std::string_view libelle(Grade grade) {
    switch (grade) {
    case Grade::Assistant:
        return "Assistant";

    case Grade::MaitreAssistant:
        return "Maître-assistant";

    case Grade::MaitreDeConferences:
        return "Maître de conférences";

    case Grade::Professeur:
        return "Professeur titulaire";
    }

    return "Grade inconnu";
}

std::string_view titre(Grade grade) {
    switch (grade) {
    case Grade::Assistant:
        return "";

    case Grade::MaitreAssistant:
    case Grade::MaitreDeConferences:
        return "Dr";

    case Grade::Professeur:
        return "Pr";
    }

    return "";
}

Enseignant::Enseignant(EtatCivil etatCivil, Grade grade, std::string specialite)
    : Personne{std::move(etatCivil)}, grade_{grade}, specialite_{std::move(specialite)} {

    verifierNonVide(specialite_, "La spécialité");
}

std::string Enseignant::nomComplet() const {
    const std::string nom = Personne::nomComplet();
    const std::string_view prefixe = titre(grade_);

    if (prefixe.empty()) {
        return nom;
    }

    return std::format("{} {}", prefixe, nom);
}

void Enseignant::attribuerUE(std::string code) {
    verifierNonVide(code, "Le code de l'UE");

    if (std::ranges::find(uesAssurees_, code) == uesAssurees_.end()) {
        uesAssurees_.push_back(std::move(code));
    }
}

bool Enseignant::assure(std::string_view code) const {
    return std::ranges::find(uesAssurees_, code) != uesAssurees_.end();
}

} // namespace uin
