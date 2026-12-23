#include "uincampus/stages/organismes/convention_stage.hpp"
#include "uincampus/stages/commun/erreurs.hpp"

#include <utility>

namespace uin::stages {

ConventionStage::ConventionStage(
    Identifiant id,
    MatriculeEtudiant matriculeEtudiant,
    Identifiant idOrganisme,
    Identifiant idTuteur,
    CodeEnseignant codeEncadrant,
    Date dateDebut,
    Date dateFin,
    std::string sujet
)
    : id_{std::move(id)},
      matriculeEtudiant_{std::move(matriculeEtudiant)},
      idOrganisme_{std::move(idOrganisme)},
      idTuteur_{std::move(idTuteur)},
      codeEncadrant_{std::move(codeEncadrant)},
      dateDebut_{dateDebut},
      dateFin_{dateFin},
      sujet_{std::move(sujet)}
{
    if (id_.empty()) {
        throw DonneeInvalide("Identifiant de convention vide");
    }

    if (matriculeEtudiant_.texte().empty()) {
        throw DonneeInvalide("Matricule etudiant vide");
    }

    if (idOrganisme_.empty()) {
        throw DonneeInvalide("Identifiant organisme vide");
    }

    if (idTuteur_.empty()) {
        throw DonneeInvalide("Identifiant tuteur vide");
    }

    if (codeEncadrant_.empty()) {
        throw DonneeInvalide("Code encadrant vide");
    }

    if (sujet_.empty()) {
        throw DonneeInvalide("Sujet du stage vide");
    }

    if (dateFin_ <= dateDebut_) {
        throw DonneeInvalide(
            "La date de fin doit etre posterieure a la date de debut"
        );
    }
}

} // namespace uin::stages
