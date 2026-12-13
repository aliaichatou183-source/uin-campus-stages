#pragma once

#include <string_view>

namespace uin::stages {

/// Vérifie qu'une chaîne n'est pas vide ni composée uniquement d'espaces.
/// @throws DonneeInvalide « <description> est obligatoire »
void exigerNonVide(std::string_view valeur, std::string_view description);

} // namespace uin::stages
