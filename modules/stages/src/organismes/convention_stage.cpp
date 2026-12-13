#include "uincampus/stages/organismes/convention_stage.hpp"

#include <utility>

namespace uin::stages {

ConventionStage::ConventionStage(Identifiant id, MatriculeEtudiant matriculeEtudiant,
                                 Identifiant idOrganisme, Identifiant idTuteur,
                                 CodeEnseignant codeEncadrant, Date dateDebut, Date dateFin,
                                 std::string sujet)
    : id_{std::move(id)}, matriculeEtudiant_{std::move(matriculeEtudiant)},
      idOrganisme_{std::move(idOrganisme)}, idTuteur_{std::move(idTuteur)},
      codeEncadrant_{std::move(codeEncadrant)}, dateDebut_{dateDebut}, dateFin_{dateFin},
      sujet_{std::move(sujet)} {

    // TODO : Membre 2
    // Implémenter les validations des données de la convention.
    // L'identifiant, l'organisme, le tuteur, l'encadrant et le sujet ne doivent pas être vides.
    // Vérifier la cohérence des dates : la date de fin doit suivre strictement la date de début.
    // Appliquer les règles métier correspondantes (voir convention_stage.hpp).
}

} // namespace uin::stages
