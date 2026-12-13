#pragma once

#include "uincampus/enseignant.hpp"
#include "uincampus/etudiant.hpp"
#include "uincampus/promotion.hpp"
#include "uincampus/stages/commun/date.hpp"
#include "uincampus/stages/organismes/convention_stage.hpp"
#include "uincampus/stages/organismes/offre_stage.hpp"
#include "uincampus/stages/organismes/organisme.hpp"
#include "uincampus/stages/organismes/tuteur.hpp"
#include "uincampus/stages/soutenances/planificateur_soutenances.hpp"
#include "uincampus/stages/suivi/jury.hpp"
#include "uincampus/stages/suivi/stage.hpp"

#include <functional>
#include <map>
#include <optional>
#include <string>
#include <string_view>

namespace uin::stages {

// [Intégration] Service de coordination du module : il détient toutes les données et
// applique les règles qui font intervenir plusieurs objets (références valides, unicité,
// cohérence entre convention, stage, jury et soutenance).
// Invariants : toute référence (organisme, tuteur, étudiant, enseignant, convention, stage)
// pointe vers un objet existant ; un étudiant a au plus une convention ; une convention a
// au plus un stage. Cette classe ne dépend ni de la console ni du format des fichiers.
// Garantie : chaque opération est « tout ou rien » (garantie forte).
//
// Identifiants : l'utilisateur ne les saisit jamais. Les méthodes `creer…` génèrent
// l'identifiant (ORG-001, TUT-001, OFF-001, CONV-001, STG-001, SOUT-001, SAL-001, ENS-001,
// matricule UIN-AAAA-NNN), garanti différent de tous les identifiants existants, et le renvoient.
// Les méthodes `ajouter…` / `enregistrer…` qui reçoivent un identifiant déjà fixé servent au
// rechargement des fichiers et aux tests.
class GestionStages {
  public:
    template <typename T> using Table = std::map<Identifiant, T, std::less<>>;

    /// Grade minimal exigé pour présider un jury (valeur par défaut : maître de conférences ;
    /// à confirmer avec le cahier des charges).
    explicit GestionStages(uin::Grade gradeMinimalPresident = uin::Grade::MaitreDeConferences);

    // ---- Référentiel issu du noyau UIN-Campus ----

    /// Enregistre un enseignant en lui attribuant le prochain code (ENS-001, ENS-002...).
    /// @return le code attribué.
    CodeEnseignant creerEnseignant(uin::Enseignant enseignant);

    /// Enregistre un étudiant en lui attribuant le prochain matricule de l'année
    /// (UIN-AAAA-001, UIN-AAAA-002...), au moyen du générateur du noyau.
    /// @throws DonneeInvalide si le nom est vide ; uin::CapaciteAtteinte si l'année est pleine.
    /// @return le matricule attribué.
    MatriculeEtudiant creerEtudiant(std::string nomComplet, int annee);

    /// @throws DonneeInvalide si le code est vide ; uin::ConflitDonnees si déjà utilisé.
    void enregistrerEnseignant(CodeEnseignant code, uin::Enseignant enseignant);

    /// Mémorise le matricule et le nom d'un étudiant du noyau.
    /// @throws uin::ConflitDonnees si le matricule est déjà enregistré.
    void enregistrerEtudiant(const uin::Etudiant &etudiant);

    /// Variante sans objet Etudiant (rechargement depuis un fichier, saisie rapide).
    /// @throws DonneeInvalide si le nom est vide ; uin::ConflitDonnees si déjà enregistré.
    void enregistrerEtudiant(MatriculeEtudiant matricule, std::string nomComplet);

    /// Enregistre les étudiants de la promotion qui ne le sont pas encore.
    void enregistrerPromotion(const uin::Promotion &promotion);

    // ---- STG-01 : organismes, tuteurs, offres ----

    /// Crée un organisme avec un identifiant généré. @return l'identifiant attribué.
    Identifiant creerOrganisme(std::string nom, std::string adresse, std::string secteurActivite);

    /// @throws EntiteIntrouvable si l'organisme est inconnu. @return l'identifiant attribué.
    Identifiant creerTuteur(std::string nom, std::string prenom, std::string fonction,
                            const Identifiant &idOrganisme);

    /// @throws EntiteIntrouvable si l'organisme est inconnu. @return l'identifiant attribué.
    Identifiant creerOffre(const Identifiant &idOrganisme, std::string intitule,
                           std::string description, unsigned dureeSemaines);

    /// @throws uin::ConflitDonnees si l'identifiant existe déjà.
    void ajouterOrganisme(Organisme organisme);

    /// @throws EntiteIntrouvable si l'organisme est inconnu ; uin::ConflitDonnees si doublon.
    void ajouterTuteur(Tuteur tuteur);

    /// @throws EntiteIntrouvable si l'organisme est inconnu ; uin::ConflitDonnees si doublon.
    void ajouterOffre(OffreStage offre);

    // ---- STG-02 : conventions ----

    /// Établit une convention avec un identifiant généré. Mêmes contrôles que ajouterConvention.
    /// @return l'identifiant attribué.
    Identifiant creerConvention(const MatriculeEtudiant &matriculeEtudiant,
                                const Identifiant &idOrganisme, const Identifiant &idTuteur,
                                const CodeEnseignant &codeEncadrant, Date dateDebut, Date dateFin,
                                std::string sujet);

    /// @throws EntiteIntrouvable si l'étudiant, l'organisme, le tuteur ou l'encadrant est inconnu.
    /// @throws DonneeInvalide si le tuteur n'appartient pas à l'organisme.
    /// @throws uin::ConflitDonnees si l'identifiant existe ou si l'étudiant a déjà une convention.
    void ajouterConvention(ConventionStage convention);

    // ---- STG-03 : suivi des stages ----

    /// Crée le stage (état « Proposé ») d'une convention ; l'étudiant et l'intitulé viennent de la
    /// convention. @throws EntiteIntrouvable, uin::ConflitDonnees (la convention a déjà un stage).
    /// @return l'identifiant attribué.
    Identifiant creerStage(std::string_view idConvention);

    /// @throws EntiteIntrouvable si la convention est inconnue.
    /// @throws DonneeInvalide si l'étudiant ne correspond pas à celui de la convention.
    /// @throws uin::ConflitDonnees si l'identifiant existe ou si la convention a déjà un stage.
    void ajouterStage(Stage stage);

    /// Fait avancer un stage d'un cran. Règle supplémentaire : on ne peut passer à « Soutenu »
    /// que si une soutenance est planifiée pour ce stage.
    /// @throws EntiteIntrouvable, TransitionStageInterdite
    void changerEtatStage(std::string_view idStage, EtatStage nouvelEtat);

    [[nodiscard]] std::optional<Stage> chercherStage(std::string_view idStage) const;

    // ---- STG-04 : jurys ----

    /// Compose le jury d'un stage : l'encadrant est celui de la convention. L'identifiant du jury
    /// est celui qu'aurait le jury de la prochaine soutenance (JUR-nnn) ; rien n'est enregistré.
    /// @throws EntiteIntrouvable si le stage ou un enseignant est inconnu.
    /// @throws JuryInvalide si le jury viole une règle (grade du président, conflit d'intérêts).
    [[nodiscard]] Jury composerJury(std::string_view idStage, const CodeEnseignant &president,
                                    const CodeEnseignant &rapporteur) const;

    // ---- STG-05 : soutenances ----

    /// Déclare une salle ; l'identifiant (SAL-001...) est généré. @return l'identifiant attribué.
    /// @throws DonneeInvalide, uin::ConflitDonnees (nom déjà pris)
    Identifiant declarerSalle(std::string nom);

    /// Ajoute une salle dont l'identifiant est déjà fixé (rechargement de fichier, tests).
    void ajouterSalle(Salle salle);

    /// Planifie une soutenance avec un identifiant généré (SOUT-001...) : compose le jury
    /// (identifiant JUR-… généré) puis réserve le créneau. Le stage doit avoir dépassé l'état
    /// « Proposé ». @return l'identifiant de la soutenance.
    /// @throws EntiteIntrouvable, JuryInvalide, ConflitSoutenance, DonneeInvalide,
    ///         uin::ConflitDonnees
    Identifiant creerSoutenance(std::string_view idStage, Date date, Heure heureDebut,
                                unsigned dureeMinutes, const Identifiant &idSalle,
                                const CodeEnseignant &president, const CodeEnseignant &rapporteur);

    /// Variante avec identifiant de soutenance imposé (rechargement de fichier, tests).
    void planifierSoutenance(Identifiant id, std::string_view idStage, Date date, Heure heureDebut,
                             unsigned dureeMinutes, const Identifiant &idSalle,
                             const CodeEnseignant &president, const CodeEnseignant &rapporteur);

    /// @throws EntiteIntrouvable si la soutenance est inconnue.
    void annulerSoutenance(std::string_view idSoutenance);

    // ---- Consultation ----

    [[nodiscard]] uin::Grade gradeMinimalPresident() const noexcept {
        return gradeMinimalPresident_;
    }

    [[nodiscard]] const Table<Organisme> &organismes() const noexcept {
        return organismes_;
    }

    [[nodiscard]] const Table<Tuteur> &tuteurs() const noexcept {
        return tuteurs_;
    }

    [[nodiscard]] const Table<OffreStage> &offres() const noexcept {
        return offres_;
    }

    [[nodiscard]] const Table<ConventionStage> &conventions() const noexcept {
        return conventions_;
    }

    [[nodiscard]] const Table<Stage> &stages() const noexcept {
        return stages_;
    }

    [[nodiscard]] const Table<uin::Enseignant> &enseignants() const noexcept {
        return enseignants_;
    }

    /// Matricule -> nom complet, pour l'affichage et la vérification des références.
    [[nodiscard]] const std::map<MatriculeEtudiant, std::string> &etudiants() const noexcept {
        return etudiants_;
    }

    [[nodiscard]] const PlanificateurSoutenances &planificateur() const noexcept {
        return planificateur_;
    }

  private:
    [[nodiscard]] Jury composerJuryAvecId(Identifiant idJury, std::string_view idStage,
                                          const CodeEnseignant &president,
                                          const CodeEnseignant &rapporteur) const;

    uin::Grade gradeMinimalPresident_;
    Table<uin::Enseignant> enseignants_;
    std::map<MatriculeEtudiant, std::string> etudiants_;
    Table<Organisme> organismes_;
    Table<Tuteur> tuteurs_;
    Table<OffreStage> offres_;
    Table<ConventionStage> conventions_;
    Table<Stage> stages_;
    PlanificateurSoutenances planificateur_;
};

} // namespace uin::stages
