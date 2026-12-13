#include "uincampus/stages/organismes/organisme.hpp"

#include <utility>

namespace uin::stages {

Organisme::Organisme(Identifiant id, std::string nom, std::string adresse,
                     std::string secteurActivite)
    : id_{std::move(id)}, nom_{std::move(nom)}, adresse_{std::move(adresse)},
      secteurActivite_{std::move(secteurActivite)} {

    // TODO : Membre 2
    // Implémenter les validations des données de l'organisme.
    // L'identifiant et le nom ne doivent pas être vides.
    // Signaler une donnée incorrecte par une exception métier (voir organisme.hpp).
}

void Organisme::modifierCoordonnees([[maybe_unused]] std::string adresse) {

    // TODO : Membre 2
    // Remplacer l'adresse de l'organisme par la nouvelle valeur.
}

} // namespace uin::stages
