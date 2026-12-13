#include "uincampus/stages/commun/identifiants.hpp"

#include "uincampus/stages/commun/erreurs.hpp"

#include <format>

namespace uin::stages {

namespace {
constexpr std::size_t maxChiffres = 8; // évite tout dépassement d'un unsigned de 32 bits
} // namespace

std::optional<unsigned> numeroIdentifiant(std::string_view prefixe, std::string_view identifiant) {
    if (!identifiant.starts_with(prefixe) || identifiant.size() <= prefixe.size() + 1 ||
        identifiant[prefixe.size()] != '-') {
        return std::nullopt;
    }

    const std::string_view chiffres = identifiant.substr(prefixe.size() + 1);
    if (chiffres.size() > maxChiffres) {
        return std::nullopt;
    }

    unsigned valeur{0};
    for (const char c : chiffres) {
        if (c < '0' || c > '9') {
            return std::nullopt;
        }
        valeur = valeur * 10 + static_cast<unsigned>(c - '0');
    }
    return valeur;
}

Identifiant formaterIdentifiant(std::string_view prefixe, unsigned numero) {
    return std::format("{}-{:03}", prefixe, numero);
}

} // namespace uin::stages
