#include "uincampus/stages/commun/date.hpp"

#include "uincampus/stages/commun/erreurs.hpp"

#include <format>
#include <ostream>

namespace uin::stages {

namespace {

// Lit exactement `largeur` chiffres à partir de `debut`.
std::optional<unsigned> lireChiffres(std::string_view texte, std::size_t debut,
                                     std::size_t largeur) {
    if (debut + largeur > texte.size()) {
        return std::nullopt;
    }

    unsigned valeur{0};
    for (std::size_t i{debut}; i < debut + largeur; ++i) {
        if (texte[i] < '0' || texte[i] > '9') {
            return std::nullopt;
        }
        valeur = valeur * 10 + static_cast<unsigned>(texte[i] - '0');
    }
    return valeur;
}

std::optional<std::chrono::sys_days> analyserJour(std::string_view texte) {
    if (texte.size() != 10 || texte[4] != '-' || texte[7] != '-') {
        return std::nullopt;
    }

    const auto annee = lireChiffres(texte, 0, 4);
    const auto mois = lireChiffres(texte, 5, 2);
    const auto jour = lireChiffres(texte, 8, 2);
    if (!annee || !mois || !jour || *annee < 1900 || *annee > 2100) {
        return std::nullopt;
    }

    const std::chrono::year_month_day ymd{std::chrono::year{static_cast<int>(*annee)},
                                          std::chrono::month{*mois}, std::chrono::day{*jour}};
    if (!ymd.ok()) {
        return std::nullopt;
    }
    return std::chrono::sys_days{ymd};
}

std::optional<unsigned> analyserMinutes(std::string_view texte) {
    if (texte.size() != 5 || texte[2] != ':') {
        return std::nullopt;
    }

    const auto heures = lireChiffres(texte, 0, 2);
    const auto minutes = lireChiffres(texte, 3, 2);
    if (!heures || !minutes || *heures > 23 || *minutes > 59) {
        return std::nullopt;
    }
    return *heures * 60 + *minutes;
}

} // namespace

// ----------------------------------------------------------------- Date

Date::Date(std::string_view texte) {
    const auto jour = analyserJour(texte);
    if (!jour) {
        throw DonneeInvalide{
            std::format("Date invalide : « {} » (format attendu : AAAA-MM-JJ)", texte)};
    }
    jour_ = *jour;
}

std::optional<Date> Date::essayer(std::string_view texte) {
    const auto jour = analyserJour(texte);
    if (!jour) {
        return std::nullopt;
    }
    return Date{*jour};
}

std::string Date::texte() const {
    return std::format("{:%F}", jour_);
}

std::ostream &operator<<(std::ostream &flux, const Date &date) {
    return flux << date.texte();
}

// ---------------------------------------------------------------- Heure

Heure::Heure(std::string_view texte) : minutes_{0} {
    const auto minutes = analyserMinutes(texte);
    if (!minutes) {
        throw DonneeInvalide{
            std::format("Heure invalide : « {} » (format attendu : HH:MM)", texte)};
    }
    minutes_ = *minutes;
}

std::optional<Heure> Heure::essayer(std::string_view texte) {
    const auto minutes = analyserMinutes(texte);
    if (!minutes) {
        return std::nullopt;
    }
    return Heure{*minutes, DejaValide{}};
}

Heure Heure::depuisMinutes(unsigned minutes) {
    if (minutes >= minutesParJour) {
        throw DonneeInvalide{std::format("Heure invalide : {} minutes depuis minuit", minutes)};
    }
    return Heure{minutes, DejaValide{}};
}

std::string Heure::texte() const {
    return std::format("{:02}:{:02}", minutes_ / 60, minutes_ % 60);
}

std::ostream &operator<<(std::ostream &flux, const Heure &heure) {
    return flux << heure.texte();
}

} // namespace uin::stages
