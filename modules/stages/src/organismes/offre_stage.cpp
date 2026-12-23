#include "uincampus/stages/organismes/offre_stage.hpp"
#include "uincampus/stages/commun/erreurs.hpp"

#include <utility>

namespace uin::stages {

OffreStage::OffreStage(Identifiant id, Identifiant idOrganisme, std::string intitule,
                       std::string description, unsigned dureeSemaines)
    : id_{std::move(id)}, idOrganisme_{std::move(idOrganisme)}, intitule_{std::move(intitule)},
      description_{std::move(description)}, dureeSemaines_{dureeSemaines} {

    if (id_.empty()) {
        throw DonneeInvalide{"L'identifiant de l'offre est obligatoire"};
    }

    if (idOrganisme_.empty()) {
        throw DonneeInvalide{"L'identifiant de l'organisme est obligatoire"};
    }

    if (intitule_.empty()) {
        throw DonneeInvalide{"L'intitule de l'offre est obligatoire"};
    }

    if (dureeSemaines_ == 0) {
        throw DonneeInvalide{"La duree du stage doit etre positive"};
    }
}

void OffreStage::modifierDescription(std::string description) {
    description_ = std::move(description);
}

} // namespace uin::stages
