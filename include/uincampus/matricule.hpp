#pragma once

#include <compare>
#include <format>
#include <iosfwd>
#include <string>
#include <string_view>

namespace uin {

class Matricule {
  public:
    class Generateur;

    static constexpr std::string_view prefixe = "UIN";
    static constexpr int numeroMax = 999;

    explicit Matricule(std::string texte);

    [[nodiscard]] static bool estValide(std::string_view texte);

    [[nodiscard]] const std::string &texte() const {
        return texte_;
    }

    [[nodiscard]] int annee() const;
    [[nodiscard]] int numero() const;

    /// Comparaisons entre deux matricules.
    friend auto operator<=>(const Matricule &, const Matricule &) = default;
    friend bool operator==(const Matricule &, const Matricule &) = default;

    /// Comparaison avec une chaîne de caractères.
    friend bool operator==(const Matricule &m, std::string_view texte) {
        return m.texte_ == texte;
    }

    friend std::ostream &operator<<(std::ostream &flux, const Matricule &m);

  private:
    std::string texte_;
};

class Matricule::Generateur {
  public:
    explicit Generateur(int annee, int dernierNumero = 0);

    /// Garantie : forte. Le compteur ne change que si le matricule est construit.
    /// @throws CapaciteAtteinte si tous les numéros sont utilisés.
    [[nodiscard]] Matricule suivant();

    [[nodiscard]] int annee() const {
        return annee_;
    }

    [[nodiscard]] int dernierNumero() const {
        return dernierNumero_;
    }

  private:
    int annee_;
    int dernierNumero_;
};

} // namespace uin

/// Formateur de Matricule pour std::format et std::println.
template <> struct std::formatter<uin::Matricule> : std::formatter<std::string_view> {
    auto format(const uin::Matricule &m, std::format_context &ctx) const {
        return std::formatter<std::string_view>::format(m.texte(), ctx);
    }
};