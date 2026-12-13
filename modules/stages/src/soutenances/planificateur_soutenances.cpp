#include "uincampus/stages/soutenances/planificateur_soutenances.hpp"

namespace uin::stages {

namespace {

// Fonction auxiliaire (signature conservée, corps provisoire).
[[maybe_unused]] bool avant([[maybe_unused]] const Soutenance &a,
                            [[maybe_unused]] const Soutenance &b) {

    // TODO : Membre 3
    // Ordre chronologique de deux soutenances : par date, puis par heure de début.
    // Sert à trier les agendas (agendaSalle, agendaMembre).

    return false; // valeur provisoire neutre
}

} // namespace

// ------------------------------------------------------------------------------ Salles

Identifiant PlanificateurSoutenances::declarerSalle([[maybe_unused]] std::string nom) {

    // TODO : Membre 3
    // Déclarer une nouvelle salle et lui attribuer un identifiant généré (SAL-001, SAL-002...).
    // Refuser un nom vide et un nom de salle déjà utilisé.
    // Renvoyer l'identifiant attribué.

    return {}; // valeur provisoire neutre
}

void PlanificateurSoutenances::ajouterSalle([[maybe_unused]] Salle salle) {

    // TODO : Membre 3
    // Ajouter une salle dont l'identifiant est déjà connu (rechargement depuis un fichier).
    // Refuser un identifiant ou un nom de salle déjà existant.
}

bool PlanificateurSoutenances::salleConnue([[maybe_unused]] std::string_view idSalle) const {

    // TODO : Membre 3
    // Indiquer si une salle est enregistrée sous cet identifiant.

    return false; // valeur provisoire neutre
}

std::vector<Salle>
PlanificateurSoutenances::sallesDisponibles([[maybe_unused]] const Date &date,
                                            [[maybe_unused]] const Heure &heureDebut,
                                            [[maybe_unused]] unsigned dureeMinutes) const {

    // TODO : Membre 3
    // Lister les salles sans soutenance qui recoupe le créneau donné.
    // Résultat classé par identifiant de salle.

    return {}; // valeur provisoire neutre
}

// ------------------------------------------------------------------------- Soutenances

Identifiant PlanificateurSoutenances::prochainIdSoutenance() const {

    // TODO : Membre 3
    // Déterminer le prochain identifiant de soutenance (SOUT-001, SOUT-002...),
    // toujours différent de ceux des soutenances déjà planifiées.

    return {}; // valeur provisoire neutre
}

void PlanificateurSoutenances::planifier([[maybe_unused]] const Soutenance &soutenance) {

    // TODO : Membre 3
    // Planifier la soutenance après avoir contrôlé les conflits :
    // - identifiant de soutenance déjà utilisé, ou stage déjà planifié ;
    // - salle non déclarée ;
    // - salle déjà occupée au même moment ;
    // - membre du jury déjà affecté à une autre soutenance au même moment.
    // Garantie forte : l'agenda reste inchangé en cas d'erreur (voir le .hpp).
}

void PlanificateurSoutenances::annuler([[maybe_unused]] std::string_view idSoutenance) {

    // TODO : Membre 3
    // Annuler (retirer de l'agenda) la soutenance dont l'identifiant est donné.
    // Signaler une soutenance inconnue par une exception métier.
}

std::optional<Soutenance>
PlanificateurSoutenances::chercher([[maybe_unused]] std::string_view idSoutenance) const {

    // TODO : Membre 3
    // Retrouver une soutenance par son identifiant (std::nullopt si absente).

    return std::nullopt; // valeur provisoire neutre
}

std::optional<Soutenance>
PlanificateurSoutenances::soutenanceDuStage([[maybe_unused]] std::string_view idStage) const {

    // TODO : Membre 3
    // Retrouver la soutenance planifiée pour un stage (std::nullopt si aucune).

    return std::nullopt; // valeur provisoire neutre
}

std::vector<Soutenance>
PlanificateurSoutenances::agendaSalle([[maybe_unused]] std::string_view idSalle) const {

    // TODO : Membre 3
    // Lister les soutenances d'une salle, triées par date puis par heure.

    return {}; // valeur provisoire neutre
}

std::vector<Soutenance>
PlanificateurSoutenances::agendaMembre([[maybe_unused]] std::string_view codeEnseignant) const {

    // TODO : Membre 3
    // Lister les soutenances où l'enseignant siège (quel que soit son rôle),
    // triées par date puis par heure.

    return {}; // valeur provisoire neutre
}

bool PlanificateurSoutenances::salleDisponible([[maybe_unused]] const Soutenance &candidate) const {

    // TODO : Membre 3
    // Vrai si aucune soutenance déjà planifiée n'occupe la même salle au même moment.

    return false; // valeur provisoire neutre
}

bool PlanificateurSoutenances::juryDisponible([[maybe_unused]] const Soutenance &candidate) const {

    // TODO : Membre 3
    // Vrai si aucun membre du jury candidat ne siège déjà dans une autre soutenance
    // au même moment.

    return false; // valeur provisoire neutre
}

} // namespace uin::stages
