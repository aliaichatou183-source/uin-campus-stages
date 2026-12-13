#include "uincampus/stages/organismes/tuteur.hpp"

#include <utility>

namespace uin::stages {

Tuteur::Tuteur(Identifiant id, std::string nom, std::string prenom, std::string fonction,
               Identifiant idOrganisme)
    : Personne{uin::EtatCivil{std::move(nom), std::move(prenom)}}, id_{std::move(id)},
      fonction_{std::move(fonction)}, idOrganisme_{std::move(idOrganisme)} {

    // TODO : Membre 2
    // Implémenter les validations des données du tuteur.
    // L'identifiant, la fonction et l'organisme ne doivent pas être vides.
    // Le nom et le prénom doivent aussi être contrôlés AVANT la construction de la partie
    // uin::Personne (liste d'initialisation) : prévoir par exemple une fonction auxiliaire
    // locale à ce fichier qui valide l'état civil, afin que toutes les erreurs de saisie
    // soient des exceptions métier du module (voir tuteur.hpp).
}

} // namespace uin::stages
