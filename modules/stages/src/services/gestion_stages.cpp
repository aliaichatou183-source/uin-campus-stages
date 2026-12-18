#include "uincampus/stages/services/gestion_stages.hpp"

#include "uincampus/erreurs.hpp"
#include "uincampus/stages/commun/erreurs.hpp"
#include "uincampus/stages/commun/identifiants.hpp"
#include "uincampus/stages/commun/validation.hpp"

#include <algorithm>
#include <format>
#include <ranges>
#include <utility>

namespace uin::stages {

namespace {

// Ajoute `valeur` à `table` sous la clé `cle`, ou signale un doublon.
template <typename T>
void inserer(GestionStages::Table<T> &table, Identifiant cle, T valeur, std::string_view nature) {
    const auto [it, insere] = table.try_emplace(std::move(cle), std::move(valeur));
    if (!insere) {
        throw uin::ConflitDonnees{std::format("{} « {} » existe déjà", nature, it->first)};
    }
}

// Renvoie l'élément de clé `cle`, ou signale qu'il n'existe pas.
template <typename T>
const T &exiger(const GestionStages::Table<T> &table, std::string_view cle,
                std::string_view nature) {
    const auto it = table.find(cle);
    if (it == table.end()) {
        throw EntiteIntrouvable{std::format("{} introuvable : « {} »", nature, cle)};
    }
    return it->second;
}

// Le jury d'une soutenance porte le même numéro qu'elle : SOUT-007 -> JUR-007.
Identifiant idJuryPour(std::string_view idSoutenance) {
    if (const auto numero = numeroIdentifiant(prefixe::soutenance, idSoutenance)) {
        return formaterIdentifiant(prefixe::jury, *numero);
    }
    return std::format("{}-{}", prefixe::jury, idSoutenance);
}

} // namespace!!!!!!

GestionStages::GestionStages(uin::Grade gradeMinimalPresident)
    : gradeMinimalPresident_{gradeMinimalPresident} {}

// ------------------------------------------------------------------ Référentiel

CodeEnseignant GestionStages::creerEnseignant(uin::Enseignant enseignant) {
    CodeEnseignant code = prochainIdentifiant(prefixe::enseignant, std::views::keys(enseignants_));
    enregistrerEnseignant(code, std::move(enseignant));
    return code;
}

MatriculeEtudiant GestionStages::creerEtudiant(std::string nomComplet, int annee) {
    exigerNonVide(nomComplet, "Le nom de l'étudiant");

    // Reprend la numérotation du noyau : dernier numéro déjà utilisé cette année-là.
    int dernierNumero{0};
    for (const auto &[matricule, nom] : etudiants_) {
        if (matricule.annee() == annee) {
            dernierNumero = std::max(dernierNumero, matricule.numero());
        }
    }

    uin::Matricule::Generateur generateur{annee, dernierNumero};
    MatriculeEtudiant matricule = generateur.suivant();
    enregistrerEtudiant(matricule, std::move(nomComplet));
    return matricule;
}

void GestionStages::enregistrerEnseignant(CodeEnseignant code, uin::Enseignant enseignant) {
    exigerNonVide(code, "Le code de l'enseignant");
    inserer(enseignants_, std::move(code), std::move(enseignant), "L'enseignant");
}

void GestionStages::enregistrerEtudiant(const uin::Etudiant &etudiant) {
    enregistrerEtudiant(etudiant.matricule(), etudiant.nomComplet());
}

void GestionStages::enregistrerEtudiant(MatriculeEtudiant matricule, std::string nomComplet) {
    exigerNonVide(nomComplet, "Le nom de l'étudiant");
    const auto [it, insere] = etudiants_.try_emplace(std::move(matricule), std::move(nomComplet));
    if (!insere) {
        throw uin::ConflitDonnees{
            std::format("L'étudiant « {} » est déjà enregistré", it->first.texte())};
    }
}

void GestionStages::enregistrerPromotion(const uin::Promotion &promotion) {
    for (const uin::Etudiant &etudiant : promotion.etudiants()) {
        etudiants_.try_emplace(etudiant.matricule(), etudiant.nomComplet());
    }
}//!!!!!!!


// ---------------------------------------------------------------------- STG-01

Identifiant GestionStages::creerOrganisme([[maybe_unused]] std::string nom,
                                          [[maybe_unused]] std::string adresse,
                                          [[maybe_unused]] std::string secteurActivite) {

    // TODO : Membre 1
    // Créer un organisme avec un identifiant généré (ORG-001...), l'ajouter et le renvoyer.

    return {}; // valeur provisoire neutre
}

Identifiant GestionStages::creerTuteur([[maybe_unused]] std::string nom,
                                       [[maybe_unused]] std::string prenom,
                                       [[maybe_unused]] std::string fonction,
                                       [[maybe_unused]] const Identifiant &idOrganisme) {

    // TODO : Membre 1
    // Créer un tuteur avec un identifiant généré (TUT-001...), l'ajouter et le renvoyer.
    // L'organisme doit exister.

    return {}; // valeur provisoire neutre
}

Identifiant GestionStages::creerOffre([[maybe_unused]] const Identifiant &idOrganisme,
                                      [[maybe_unused]] std::string intitule,
                                      [[maybe_unused]] std::string description,
                                      [[maybe_unused]] unsigned dureeSemaines) {

    // TODO : Membre 1
    // Créer une offre avec un identifiant généré (OFF-001...), l'ajouter et la renvoyer.
    // L'organisme doit exister.

    return {}; // valeur provisoire neutre
}

void GestionStages::ajouterOrganisme([[maybe_unused]] Organisme organisme) {

    // TODO : Membre 1
    // Ajouter l'organisme au service. Refuser un identifiant déjà utilisé.
}

void GestionStages::ajouterTuteur([[maybe_unused]] Tuteur tuteur) {

    // TODO : Membre 1
    // Ajouter le tuteur. L'organisme du tuteur doit exister ; refuser un doublon.
}

void GestionStages::ajouterOffre([[maybe_unused]] OffreStage offre) {

    // TODO : Membre 1
    // Ajouter l'offre. L'organisme de l'offre doit exister ; refuser un doublon.
}

// ---------------------------------------------------------------------- STG-02

Identifiant GestionStages::creerConvention(
    [[maybe_unused]] const MatriculeEtudiant &matriculeEtudiant,
    [[maybe_unused]] const Identifiant &idOrganisme, [[maybe_unused]] const Identifiant &idTuteur,
    [[maybe_unused]] const CodeEnseignant &codeEncadrant, [[maybe_unused]] Date dateDebut,
    [[maybe_unused]] Date dateFin, [[maybe_unused]] std::string sujet) {

    // TODO : Membre 1
    // Créer une convention avec un identifiant généré (CONV-001...), l'ajouter et le renvoyer.
    // Mêmes contrôles que ajouterConvention.

    return {}; // valeur provisoire neutre
}

void GestionStages::ajouterConvention([[maybe_unused]] ConventionStage convention) {

    // TODO : Membre 1
    // Ajouter la convention après contrôle des références :
    // - l'étudiant, l'organisme, le tuteur et l'encadrant doivent exister ;
    // - le tuteur doit appartenir à l'organisme de la convention ;
    // - un étudiant n'a qu'une seule convention ;
    // - refuser un identifiant déjà utilisé.
}

// ---------------------------------------------------------------------- STG-03

Identifiant GestionStages::creerStage([[maybe_unused]] std::string_view idConvention) {

    // TODO : Membre 1
    // Créer le stage (état « Proposé ») d'une convention existante, avec un identifiant
    // généré (STG-001...). L'étudiant et l'intitulé viennent de la convention.

    return {}; // valeur provisoire neutre
}

void GestionStages::ajouterStage([[maybe_unused]] Stage stage) {

    // TODO : Membre 1
    // Ajouter le stage après contrôle : la convention existe, l'étudiant correspond à celui
    // de la convention, la convention n'a pas déjà un stage, l'identifiant est libre.
}

void GestionStages::changerEtatStage([[maybe_unused]] std::string_view idStage,
                                     [[maybe_unused]] EtatStage nouvelEtat) {

    // TODO : Membre 1
    // Faire changer d'état un stage existant en respectant les transitions autorisées.
    // Règle supplémentaire : on ne passe à « Soutenu » que si une soutenance est planifiée
    // pour ce stage.
}

std::optional<Stage> GestionStages::chercherStage([[maybe_unused]] std::string_view idStage) const {

    // TODO : Membre 1
    // Retrouver un stage par son identifiant (std::nullopt si absent).

    return std::nullopt; // valeur provisoire neutre
}

// ---------------------------------------------------------------------- STG-04

Jury GestionStages::composerJury([[maybe_unused]] std::string_view idStage,
                                 [[maybe_unused]] const CodeEnseignant &president,
                                 [[maybe_unused]] const CodeEnseignant &rapporteur) const {
    // TODO : Membre 1
    // Composer le jury d'un stage : l'encadrant est celui de la convention, les grades
    // viennent du référentiel des enseignants. L'identifiant du jury est celui qu'aurait
    // le jury de la prochaine soutenance (JUR-nnn) ; rien n'est enregistré.
    throw std::logic_error{
        "GestionStages::composerJury : non implémenté (valeur de retour sans équivalent neutre)"};
}

Jury GestionStages::composerJuryAvecId([[maybe_unused]] Identifiant idJury,
                                       [[maybe_unused]] std::string_view idStage,
                                       [[maybe_unused]] const CodeEnseignant &president,
                                       [[maybe_unused]] const CodeEnseignant &rapporteur) const {
    // TODO : Membre 1
    // Composer le jury d'un stage avec l'identifiant de jury imposé (même règles que
    // composerJury : stage et enseignants existants, encadrant de la convention).
    throw std::logic_error{"GestionStages::composerJuryAvecId : non implémenté (valeur de retour "
                           "sans équivalent neutre)"};
}

// ---------------------------------------------------------------------- STG-05

Identifiant GestionStages::declarerSalle([[maybe_unused]] std::string nom) {

    // TODO : Membre 1
    // Déclarer une salle via le planificateur et renvoyer son identifiant.

    return {}; // valeur provisoire neutre
}

void GestionStages::ajouterSalle([[maybe_unused]] Salle salle) {

    // TODO : Membre 1
    // Ajouter une salle à identifiant déjà fixé via le planificateur.
}

Identifiant GestionStages::creerSoutenance([[maybe_unused]] std::string_view idStage,
                                           [[maybe_unused]] Date date,
                                           [[maybe_unused]] Heure heureDebut,
                                           [[maybe_unused]] unsigned dureeMinutes,
                                           [[maybe_unused]] const Identifiant &idSalle,
                                           [[maybe_unused]] const CodeEnseignant &president,
                                           [[maybe_unused]] const CodeEnseignant &rapporteur) {

    // TODO : Membre 1
    // Planifier une soutenance avec un identifiant généré (SOUT-001...) et renvoyer
    // cet identifiant (voir planifierSoutenance).

    return {}; // valeur provisoire neutre
}

void GestionStages::planifierSoutenance([[maybe_unused]] Identifiant id,
                                        [[maybe_unused]] std::string_view idStage,
                                        [[maybe_unused]] Date date,
                                        [[maybe_unused]] Heure heureDebut,
                                        [[maybe_unused]] unsigned dureeMinutes,
                                        [[maybe_unused]] const Identifiant &idSalle,
                                        [[maybe_unused]] const CodeEnseignant &president,
                                        [[maybe_unused]] const CodeEnseignant &rapporteur) {

    // TODO : Membre 1
    // Planifier la soutenance d'un stage existant dont l'état a dépassé « Proposé » :
    // composer le jury (identifiant dérivé de celui de la soutenance) puis réserver le créneau
    // dans le planificateur.
}

void GestionStages::annulerSoutenance([[maybe_unused]] std::string_view idSoutenance) {

    // TODO : Membre 1
    // Annuler la soutenance via le planificateur.
}

} // namespace uin::stages
