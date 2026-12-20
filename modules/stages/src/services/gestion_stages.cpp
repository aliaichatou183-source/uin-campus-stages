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

Identifiant GestionStages::creerOrganisme(std::string nom, std::string adresse,
                                          std::string secteurActivite) {
    Identifiant id = prochainIdentifiant(prefixe::organisme, std::views::keys(organismes_));
    ajouterOrganisme(Organisme{id, std::move(nom), std::move(adresse), std::move(secteurActivite)});
    return id;
}

Identifiant GestionStages::creerTuteur(std::string nom, std::string prenom, std::string fonction,
                                       const Identifiant &idOrganisme) {
    Identifiant id = prochainIdentifiant(prefixe::tuteur, std::views::keys(tuteurs_));
    ajouterTuteur(Tuteur{id, std::move(nom), std::move(prenom), std::move(fonction), idOrganisme});
    return id;
}

Identifiant GestionStages::creerOffre(const Identifiant &idOrganisme, std::string intitule,
                                      std::string description, unsigned dureeSemaines) {
    Identifiant id = prochainIdentifiant(prefixe::offre, std::views::keys(offres_));
    ajouterOffre(
        OffreStage{id, idOrganisme, std::move(intitule), std::move(description), dureeSemaines});
    return id;
}

void GestionStages::ajouterOrganisme(Organisme organisme) {
    Identifiant id = organisme.id();
    inserer(organismes_, std::move(id), std::move(organisme), "L'organisme");
}

void GestionStages::ajouterTuteur(Tuteur tuteur) {
    exiger(organismes_, tuteur.idOrganisme(), "Organisme");
    Identifiant id = tuteur.id();
    inserer(tuteurs_, std::move(id), std::move(tuteur), "Le tuteur");
}

void GestionStages::ajouterOffre(OffreStage offre) {
    exiger(organismes_, offre.idOrganisme(), "Organisme");
    Identifiant id = offre.id();
    inserer(offres_, std::move(id), std::move(offre), "L'offre");
}//!!!!!!!

// ---------------------------------------------------------------------- STG-02

Identifiant GestionStages::creerConvention(const MatriculeEtudiant &matriculeEtudiant,
                                           const Identifiant &idOrganisme,
                                           const Identifiant &idTuteur,
                                           const CodeEnseignant &codeEncadrant, Date dateDebut,
                                           Date dateFin, std::string sujet) {
    Identifiant id = prochainIdentifiant(prefixe::convention, std::views::keys(conventions_));
    ajouterConvention(ConventionStage{id, matriculeEtudiant, idOrganisme, idTuteur, codeEncadrant,
                                      dateDebut, dateFin, std::move(sujet)});
    return id;
}

void GestionStages::ajouterConvention(ConventionStage convention) {
    if (!etudiants_.contains(convention.matriculeEtudiant())) {
        throw EntiteIntrouvable{
            std::format("Étudiant introuvable : « {} »", convention.matriculeEtudiant().texte())};
    }
    exiger(organismes_, convention.idOrganisme(), "Organisme");
    const Tuteur &tuteur = exiger(tuteurs_, convention.idTuteur(), "Tuteur");
    exiger(enseignants_, convention.codeEncadrant(), "Encadrant universitaire");

    if (tuteur.idOrganisme() != convention.idOrganisme()) {
        throw DonneeInvalide{std::format("Le tuteur « {} » n'appartient pas à l'organisme « {} »",
                                         tuteur.id(), convention.idOrganisme())};
    }

    const bool dejaConventionne = std::ranges::any_of(conventions_, [&](const auto &paire) {
        return paire.second.matriculeEtudiant() == convention.matriculeEtudiant();
    });
    if (dejaConventionne) {
        throw uin::ConflitDonnees{std::format("L'étudiant « {} » a déjà une convention",
                                              convention.matriculeEtudiant().texte())};
    }

    Identifiant id = convention.id();
    inserer(conventions_, std::move(id), std::move(convention), "La convention");
}

// ---------------------------------------------------------------------- STG-03

Identifiant GestionStages::creerStage(std::string_view idConvention) {
    const ConventionStage &convention = exiger(conventions_, idConvention, "Convention");
    Identifiant id = prochainIdentifiant(prefixe::stage, std::views::keys(stages_));
    ajouterStage(Stage{id, convention.matriculeEtudiant(), convention.id(), convention.sujet()});
    return id;
}

void GestionStages::ajouterStage(Stage stage) {
    const ConventionStage &convention = exiger(conventions_, stage.idConvention(), "Convention");

    if (stage.matriculeEtudiant() != convention.matriculeEtudiant()) {
        throw DonneeInvalide{std::format("Le stage « {} » ne correspond pas à l'étudiant de la "
                                         "convention « {} »",
                                         stage.id(), convention.id())};
    }

    const bool conventionDejaUtilisee = std::ranges::any_of(stages_, [&](const auto &paire) {
        return paire.second.idConvention() == stage.idConvention();
    });
    if (conventionDejaUtilisee) {
        throw uin::ConflitDonnees{
            std::format("La convention « {} » a déjà un stage", stage.idConvention())};
    }

    Identifiant id = stage.id();
    inserer(stages_, std::move(id), std::move(stage), "Le stage");
}

void GestionStages::changerEtatStage(std::string_view idStage, EtatStage nouvelEtat) {
    const auto it = stages_.find(idStage);
    if (it == stages_.end()) {
        throw EntiteIntrouvable{std::format("Stage introuvable : « {} »", idStage)};
    }

    if (nouvelEtat == EtatStage::Soutenu && transitionAutorisee(it->second.etat(), nouvelEtat) &&
        !planificateur_.soutenanceDuStage(idStage)) {
        throw TransitionStageInterdite{
            "Impossible de passer à « Soutenu » : aucune soutenance n'est planifiée"};
    }

    it->second.changerEtat(nouvelEtat);
}

std::optional<Stage> GestionStages::chercherStage(std::string_view idStage) const {
    const auto it = stages_.find(idStage);
    if (it == stages_.end()) {
        return std::nullopt;
    }
    return it->second;
}//§§§§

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
