#pragma once

#include "uincampus/stages/commun/types.hpp"

#include <algorithm>
#include <optional>
#include <ranges>
#include <string_view>

namespace uin::stages {

// Préfixes des identifiants générés automatiquement par le module.
// Format d'un identifiant : « PREFIXE-NNN » (ex. ORG-001, STG-012, SOUT-104).
namespace prefixe {
inline constexpr std::string_view organisme = "ORG";
inline constexpr std::string_view tuteur = "TUT";
inline constexpr std::string_view offre = "OFF";
inline constexpr std::string_view convention = "CONV";
inline constexpr std::string_view stage = "STG";
inline constexpr std::string_view soutenance = "SOUT";
inline constexpr std::string_view jury = "JUR";
inline constexpr std::string_view salle = "SAL";
inline constexpr std::string_view enseignant = "ENS";
} // namespace prefixe

/// Extrait le numéro d'un identifiant « PREFIXE-NNN » ; std::nullopt s'il n'a pas cette forme.
[[nodiscard]] std::optional<unsigned> numeroIdentifiant(std::string_view prefixe,
                                                        std::string_view identifiant);

/// Construit « PREFIXE-NNN » (au moins 3 chiffres).
[[nodiscard]] Identifiant formaterIdentifiant(std::string_view prefixe, unsigned numero);

/// Génère l'identifiant suivant : (plus grand numéro existant pour ce préfixe) + 1.
/// Les identifiants qui n'ont pas la forme « PREFIXE-NNN » sont ignorés. L'identifiant
/// produit est donc toujours différent de tous ceux de `existants`.
template <std::ranges::input_range R>
[[nodiscard]] Identifiant prochainIdentifiant(std::string_view prefixe, const R &existants) {
    unsigned maximum{0};
    for (const auto &identifiant : existants) {
        if (const auto numero = numeroIdentifiant(prefixe, identifiant)) {
            maximum = std::max(maximum, *numero);
        }
    }
    return formaterIdentifiant(prefixe, maximum + 1);
}

} // namespace uin::stages
