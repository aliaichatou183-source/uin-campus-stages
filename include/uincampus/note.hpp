#pragma once

#include "uincampus/regles.hpp"

#include <compare>
#include <expected>
#include <format>
#include <iosfwd>
#include <string>

namespace uin {

/// Note sur 20.
/// Invariant : noteMin <= valeur() <= noteMax.
class Note {
  public:
    /// @throws std::invalid_argument si la valeur est hors de [noteMin ; noteMax]
    explicit Note(double valeur);

    /// Version sans exception : renvoie la note ou un message d’erreur.
    [[nodiscard]] static std::expected<Note, std::string> essayer(double valeur);

    /// Construit une note sur 20 à partir d'un autre barème.
    [[nodiscard]] static Note depuisBareme(double valeur, double bareme);

    [[nodiscard]] double valeur() const {
        return valeur_;
    }

    [[nodiscard]] bool estValidante() const {
        return valeur_ >= seuilValidation;
    }

    [[nodiscard]] Mention mention() const {
        return mentionPour(valeur_);
    }

    /// Génère les comparaisons entre deux notes.
    friend auto operator<=>(const Note &, const Note &) = default;

    /// Affichage avec std::cout.
    friend std::ostream &operator<<(std::ostream &flux, const Note &note);

  private:
    double valeur_;
};

namespace litteraux {

/// Littéraux : 14.5_note ou 16_note.
[[nodiscard]] Note operator""_note(long double valeur);
[[nodiscard]] Note operator""_note(unsigned long long valeur);

} // namespace litteraux

} // namespace uin

/// Permet d'utiliser Note avec std::format et std::println.
template <> struct std::formatter<uin::Note> : std::formatter<double> {
    auto format(const uin::Note &note, std::format_context &ctx) const {
        return std::formatter<double>::format(note.valeur(), ctx);
    }
};