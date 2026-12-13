#include "uincampus/evaluation.hpp"

#include <cassert>
#include <format>
#include <stdexcept>

namespace uin {

Note ModeEvaluation::noteFinale(std::span<const Note> epreuves) const {
    if (epreuves.size() != nombreEpreuves()) {
        throw std::invalid_argument(std::format("{}: {} note(s) attendue(s), {} reçue(s)",
                                                description(), nombreEpreuves(), epreuves.size()));
    }

    return Note{calculer(epreuves)};
}

std::string ModeEvaluation::libelleEpreuve(std::size_t indice) const {
    assert(indice < nombreEpreuves() && "ModeEvaluation::libelleEpreuve : indice invalide");

    return libelle(indice);
}

// Examen seul

std::unique_ptr<ModeEvaluation> ExamenSeul::cloner() const {
    return std::make_unique<ExamenSeul>(*this);
}

ParametresEvaluation ExamenSeul::parametres() const {
    return ParametresEvaluation{.type = TypeEvaluation::ExamenSeul};
}

double ExamenSeul::calculer(std::span<const Note> epreuves) const {
    return epreuves[0].valeur();
}

std::string ExamenSeul::libelle(std::size_t) const {
    return "Examen";
}

// Contrôle continu et examen

ControleContinuEtExamen::ControleContinuEtExamen(double poidsControleContinu)
    : poidsControleContinu_{poidsControleContinu} {

    if (!(poidsControleContinu_ > 0.0 && poidsControleContinu_ < 1.0)) {
        throw std::invalid_argument(
            std::format("Poids du contrôle continu invalide : {}", poidsControleContinu_));
    }
}

std::string ControleContinuEtExamen::description() const {
    return std::format("Contrôle continu {:.0f} % + examen {:.0f} %", 100.0 * poidsControleContinu_,
                       100.0 * (1.0 - poidsControleContinu_));
}

std::unique_ptr<ModeEvaluation> ControleContinuEtExamen::cloner() const {
    return std::make_unique<ControleContinuEtExamen>(*this);
}

ParametresEvaluation ControleContinuEtExamen::parametres() const {
    return ParametresEvaluation{.type = TypeEvaluation::ControleContinuEtExamen,
                                .poidsControleContinu = poidsControleContinu_};
}

double ControleContinuEtExamen::calculer(std::span<const Note> epreuves) const {

    return poidsControleContinu_ * epreuves[0].valeur() +
           (1.0 - poidsControleContinu_) * epreuves[1].valeur();
}

std::string ControleContinuEtExamen::libelle(std::size_t indice) const {
    return std::string{libelles_[indice]};
}

// Moyenne des devoirs

MoyenneDesDevoirs::MoyenneDesDevoirs(int nombreDevoirs)
    : nombreDevoirs_{nombreDevoirs < 2 ? 0 : static_cast<std::size_t>(nombreDevoirs)} {

    if (nombreDevoirs_ < 2) {
        throw std::invalid_argument(std::format("Nombre de devoirs invalide : {}", nombreDevoirs));
    }
}

std::string MoyenneDesDevoirs::description() const {
    return std::format("Moyenne de {} devoirs", nombreDevoirs_);
}

std::unique_ptr<ModeEvaluation> MoyenneDesDevoirs::cloner() const {
    return std::make_unique<MoyenneDesDevoirs>(*this);
}

ParametresEvaluation MoyenneDesDevoirs::parametres() const {
    return ParametresEvaluation{.type = TypeEvaluation::MoyenneDesDevoirs,
                                .nombreDevoirs = static_cast<int>(nombreDevoirs_)};
}

double MoyenneDesDevoirs::calculer(std::span<const Note> epreuves) const {

    double somme{0.0};

    for (const Note &note : epreuves) {
        somme += note.valeur();
    }

    return somme / static_cast<double>(epreuves.size());
}

std::string MoyenneDesDevoirs::libelle(std::size_t indice) const {
    return std::format("Devoir {}", indice + 1);
}

// Fabrique

std::unique_ptr<ModeEvaluation> creerModeEvaluation(const ParametresEvaluation &parametres) {

    switch (parametres.type) {
    case TypeEvaluation::ExamenSeul:
        return std::make_unique<ExamenSeul>();

    case TypeEvaluation::ControleContinuEtExamen:
        return std::make_unique<ControleContinuEtExamen>(parametres.poidsControleContinu);

    case TypeEvaluation::MoyenneDesDevoirs:
        return std::make_unique<MoyenneDesDevoirs>(parametres.nombreDevoirs);
    }

    throw std::invalid_argument("Type de mode d'évaluation inconnu");
}

} // namespace uin
