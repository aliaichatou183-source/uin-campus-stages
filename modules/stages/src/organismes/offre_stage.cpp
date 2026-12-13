#include "uincampus/stages/organismes/offre_stage.hpp"

#include <utility>

namespace uin::stages {

OffreStage::OffreStage(Identifiant id, Identifiant idOrganisme, std::string intitule,
                       std::string description, unsigned dureeSemaines)
    : id_{std::move(id)}, idOrganisme_{std::move(idOrganisme)}, intitule_{std::move(intitule)},
      description_{std::move(description)}, dureeSemaines_{dureeSemaines} {

    // TODO : Membre 2
    // Implémenter les validations des données de l'offre.
    // L'identifiant, l'organisme et l'intitulé ne doivent pas être vides.
    // La durée en semaines doit être strictement positive.
    // Signaler une donnée incorrecte par une exception métier (voir offre_stage.hpp).
}

void OffreStage::modifierDescription([[maybe_unused]] std::string description) {

    // TODO : Membre 2
    // Remplacer la description de l'offre par la nouvelle valeur.
}

} // namespace uin::stages
