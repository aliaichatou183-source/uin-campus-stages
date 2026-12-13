
#pragma once

#include <string>
#include <string_view>

namespace uin {

/// Numéro de version du projet (ex. "0.1.0").
[[nodiscard]] std::string_view version();

/// Description de la construction : projet, version,
/// compilateur, norme C++ et configuration.
[[nodiscard]] std::string informationsConstruction();

} // namespace uin
