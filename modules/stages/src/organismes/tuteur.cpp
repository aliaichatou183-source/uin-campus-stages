#include "uincampus/stages/organismes/tuteur.hpp"
#include "uincampus/stages/commun/erreurs.hpp"

#include <utility>

namespace uin::stages {

namespace {

uin::EtatCivil verifierEtatCivil(std::string nom, std::string prenom) {
    if (nom.empty()) {
        throw DonneeInvalide("Le nom du tuteur est obligatoire");
    }

    if (prenom.empty()) {
        throw DonneeInvalide("Le prenom du tuteur est obligatoire");
    }

    return {std::move(nom), std::move(prenom)};
}

} // namespace

Tuteur::Tuteur(Identifiant id, std::string nom, std::string prenom,
               std::string fonction, Identifiant idOrganisme)
    : Personne{verifierEtatCivil(std::move(nom), std::move(prenom))},
      id_{std::move(id)},
      fonction_{std::move(fonction)},
      idOrganisme_{std::move(idOrganisme)} {

    if (id_.empty()) {
        throw DonneeInvalide("Identifiant du tuteur vide");
    }

    if (fonction_.empty()) {
        throw DonneeInvalide("Fonction du tuteur vide");
    }

    if (idOrganisme_.empty()) {
        throw DonneeInvalide("Identifiant de l'organisme vide");
    }
}

} // namespace uin::stages
