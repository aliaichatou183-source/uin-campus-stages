#pragma once

#include <chrono>
#include <iosfwd>
#include <optional>
#include <string>
#include <string_view>

namespace uin::stages {

// Date du calendrier grégorien, écrite « AAAA-MM-JJ ».
// Invariant : la date existe réellement (pas de 31 février) et l'année est comprise
// entre 1900 et 2100. Les dates se comparent chronologiquement.
class Date {
  public:
    /// @throws DonneeInvalide si le texte n'est pas une date « AAAA-MM-JJ » valide.
    explicit Date(std::string_view texte);

    /// Version sans exception : std::nullopt si le texte est invalide.
    [[nodiscard]] static std::optional<Date> essayer(std::string_view texte);

    [[nodiscard]] std::string texte() const;

    friend auto operator<=>(const Date &, const Date &) = default;
    friend bool operator==(const Date &, const Date &) = default;
    friend std::ostream &operator<<(std::ostream &flux, const Date &date);

  private:
    explicit Date(std::chrono::sys_days jour) noexcept : jour_{jour} {}

    std::chrono::sys_days jour_;
};

// Heure de la journée, écrite « HH:MM », stockée en minutes depuis minuit.
// Invariant : 00:00 <= heure <= 23:59.
class Heure {
  public:
    static constexpr unsigned minutesParJour = 24 * 60;

    /// @throws DonneeInvalide si le texte n'est pas une heure « HH:MM » valide.
    explicit Heure(std::string_view texte);

    /// Version sans exception : std::nullopt si le texte est invalide.
    [[nodiscard]] static std::optional<Heure> essayer(std::string_view texte);

    /// @throws DonneeInvalide si minutes >= 1440.
    [[nodiscard]] static Heure depuisMinutes(unsigned minutes);

    [[nodiscard]] unsigned minutes() const noexcept {
        return minutes_;
    }

    [[nodiscard]] std::string texte() const;

    friend auto operator<=>(const Heure &, const Heure &) = default;
    friend bool operator==(const Heure &, const Heure &) = default;
    friend std::ostream &operator<<(std::ostream &flux, const Heure &heure);

  private:
    struct DejaValide {};
    Heure(unsigned minutes, DejaValide) noexcept : minutes_{minutes} {}

    unsigned minutes_;
};

} // namespace uin::stages
