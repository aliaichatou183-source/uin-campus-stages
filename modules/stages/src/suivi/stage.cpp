#include "uincampus/stages/suivi/stage.hpp"

#include "uincampus/stages/commun/erreurs.hpp"
#include "uincampus/stages/commun/validation.hpp"

#include <format>
#include <utility>

namespace uin::stages {

Stage::Stage(Identifiant id, MatriculeEtudiant matriculeEtudiant, Identifiant idConvention,
             std::string intitule)
    : Stage{std::move(id), std::move(matriculeEtudiant), std::move(idConvention),
            std::move(intitule), EtatStage::Propose} {}

Stage::Stage(Identifiant id, MatriculeEtudiant matriculeEtudiant, Identifiant idConvention,
             std::string intitule, EtatStage etat)
    : id_{std::move(id)}, matriculeEtudiant_{std::move(matriculeEtudiant)},
      idConvention_{std::move(idConvention)}, intitule_{std::move(intitule)}, etat_{etat} {
    exigerNonVide(id_, "L'identifiant du stage");
    exigerNonVide(idConvention_, "La convention du stage");
    exigerNonVide(intitule_, "L'intitulé du stage");
}

void Stage::changerEtat(EtatStage nouvelEtat) {
    if (!transitionAutorisee(etat_, nouvelEtat)) {
        throw TransitionStageInterdite{std::format("Transition interdite : « {} » -> « {} »",
                                                   libelle(etat_), libelle(nouvelEtat))};
    }
    etat_ = nouvelEtat;
}

} // namespace uin::stages
