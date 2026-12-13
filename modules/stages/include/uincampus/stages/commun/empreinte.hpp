#pragma once

#include <string>
#include <string_view>

namespace uin::stages {

// Fonctions de hachage utilisées pour garantir l'intégrité des fichiers CSV.
// Implémentation autonome de SHA-256 (FIPS 180-4) et HMAC-SHA256 (RFC 2104), sans bibliothèque
// externe ; vérifiée par les vecteurs de test officiels dans tests/test_persistance.cpp.

/// Empreinte SHA-256, en hexadécimal minuscule (64 caractères).
[[nodiscard]] std::string sha256Hex(std::string_view donnees);

/// Code d'authentification HMAC-SHA256, en hexadécimal minuscule (64 caractères).
[[nodiscard]] std::string hmacSha256Hex(std::string_view cle, std::string_view message);

} // namespace uin::stages
