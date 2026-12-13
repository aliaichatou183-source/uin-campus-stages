#pragma once

#include <iosfwd>
#include <optional>
#include <string_view>

namespace uin::stages {

// [Membre 2] États successifs d'un stage (cahier des charges, STG-03).
// Cycle de vie linéaire : chaque état n'a qu'un seul successeur autorisé.
enum class EtatStage { Propose, ConventionSignee, EnCours, RapportDepose, Soutenu, Valide };

/// Libellé lisible (ex. « Convention signée »), utilisé aussi dans les fichiers CSV.
[[nodiscard]] std::string_view libelle(EtatStage etat) noexcept;

/// Retrouve un état à partir de son libellé ; std::nullopt si inconnu.
[[nodiscard]] std::optional<EtatStage> etatDepuisLibelle(std::string_view texte) noexcept;

/// Seul successeur autorisé, ou std::nullopt si l'état est final (Valide).
[[nodiscard]] std::optional<EtatStage> etatSuivant(EtatStage etat) noexcept;

/// Vrai uniquement si `suivant` est le successeur immédiat de `actuel`.
[[nodiscard]] bool transitionAutorisee(EtatStage actuel, EtatStage suivant) noexcept;

std::ostream &operator<<(std::ostream &flux, EtatStage etat);

} // namespace uin::stages
