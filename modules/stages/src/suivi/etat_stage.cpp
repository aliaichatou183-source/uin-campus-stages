#include "uincampus/stages/suivi/etat_stage.hpp"

#include <array>
#include <ostream>

namespace uin::stages {

namespace {

constexpr std::array<EtatStage, 6> tousLesEtats{EtatStage::Propose, EtatStage::ConventionSignee,
                                                EtatStage::EnCours, EtatStage::RapportDepose,
                                                EtatStage::Soutenu, EtatStage::Valide};

} // namespace

std::string_view libelle(EtatStage etat) noexcept {
    switch (etat) {
    case EtatStage::Propose:
        return "Proposé";
    case EtatStage::ConventionSignee:
        return "Convention signée";
    case EtatStage::EnCours:
        return "En cours";
    case EtatStage::RapportDepose:
        return "Rapport déposé";
    case EtatStage::Soutenu:
        return "Soutenu";
    case EtatStage::Valide:
        return "Validé";
    }
    return "État inconnu";
}

std::optional<EtatStage> etatDepuisLibelle(std::string_view texte) noexcept {
    for (const EtatStage etat : tousLesEtats) {
        if (libelle(etat) == texte) {
            return etat;
        }
    }
    return std::nullopt;
}

std::optional<EtatStage> etatSuivant(EtatStage etat) noexcept {
    for (std::size_t i{0}; i + 1 < tousLesEtats.size(); ++i) {
        if (tousLesEtats[i] == etat) {
            return tousLesEtats[i + 1];
        }
    }
    return std::nullopt;
}

bool transitionAutorisee(EtatStage actuel, EtatStage suivant) noexcept {
    const auto attendu = etatSuivant(actuel);
    return attendu.has_value() && *attendu == suivant;
}

std::ostream &operator<<(std::ostream &flux, EtatStage etat) {
    return flux << libelle(etat);
}

} // namespace uin::stages
