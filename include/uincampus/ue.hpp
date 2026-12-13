#pragma once

#include "uincampus/evaluation.hpp"
#include "uincampus/note.hpp"

#include <memory>
#include <span>
#include <string>

namespace uin {

/// Unité d'enseignement.
/// Invariants : code et intitulé non vides ; crédits et coefficient positifs ;
/// un mode d'évaluation est toujours présent.
class UE {
  public:
    UE(std::string code, std::string intitule, int credits, double coefficient,
       std::shared_ptr<const ModeEvaluation> evaluation = nullptr);

    /// Examen seul, coefficient égal au nombre de crédits.
    UE(std::string code, std::string intitule, int credits);

    [[nodiscard]] const std::string &code() const {
        return code_;
    }

    [[nodiscard]] const std::string &intitule() const {
        return intitule_;
    }

    [[nodiscard]] int credits() const {
        return credits_;
    }

    [[nodiscard]] double coefficient() const {
        return coefficient_;
    }

    [[nodiscard]] const ModeEvaluation &evaluation() const {
        return *evaluation_;
    }

    /// Calcule la note finale en déléguant au mode d'évaluation.
    [[nodiscard]] Note noteFinale(std::span<const Note> epreuves) const {
        return evaluation_->noteFinale(epreuves);
    }

  private:
    std::string code_;
    std::string intitule_;
    int credits_;
    double coefficient_;
    std::shared_ptr<const ModeEvaluation> evaluation_;
};

} // namespace uin
