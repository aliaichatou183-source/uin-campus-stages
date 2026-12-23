#include "uincampus/stages/organismes/organisme.hpp"
#include "uincampus/stages/commun/validation.hpp"

#include <utility>

namespace uin::stages {

Organisme::Organisme(Identifiant id, std::string nom, std::string adresse,
                     std::string secteurActivite)
    : id_{std::move(id)}, nom_{std::move(nom)}, adresse_{std::move(adresse)},
      secteurActivite_{std::move(secteurActivite)} {

    exigerNonVide(id_, "Identifiant de l'organisme");
    exigerNonVide(nom_, "Nom de l'organisme");
}

void Organisme::modifierCoordonnees(std::string adresse) {
    adresse_ = std::move(adresse);
}

} // namespace uin::stages
