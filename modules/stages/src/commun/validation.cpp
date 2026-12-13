#include "uincampus/stages/commun/validation.hpp"

#include "uincampus/stages/commun/erreurs.hpp"

#include <format>
#include <string_view>

namespace uin::stages {

void exigerNonVide(std::string_view valeur, std::string_view description) {
    if (valeur.find_first_not_of(" \t\r\n") == std::string_view::npos) {
        throw DonneeInvalide{std::format("{} est obligatoire", description)};
    }
}

} // namespace uin::stages
