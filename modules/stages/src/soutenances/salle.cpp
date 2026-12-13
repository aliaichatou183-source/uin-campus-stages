#include "uincampus/stages/soutenances/salle.hpp"

#include <utility>

namespace uin::stages {

Salle::Salle(Identifiant id, std::string nom) : id_{std::move(id)}, nom_{std::move(nom)} {

    // TODO : Membre 3
    // Implémenter les validations des données de la salle.
    // L'identifiant et le nom ne doivent pas être vides.
    // Signaler une donnée incorrecte par une exception métier (voir salle.hpp).
}

} // namespace uin::stages
