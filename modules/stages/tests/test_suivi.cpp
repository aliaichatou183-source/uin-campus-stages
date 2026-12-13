// Tests du Membre 2 : états de stage, transitions et jurys (STG-03, STG-04).

#include "outils_test.hpp"

#include <sstream>

using namespace uin::stages;
using namespace uin::stages::tests;

namespace {

void testEtats(Verificateur &v) {
    v.groupe("États et transitions");

    v.verifier(transitionAutorisee(EtatStage::Propose, EtatStage::ConventionSignee),
               "Proposé -> Convention signée");
    v.verifier(transitionAutorisee(EtatStage::ConventionSignee, EtatStage::EnCours),
               "Convention signée -> En cours");
    v.verifier(transitionAutorisee(EtatStage::EnCours, EtatStage::RapportDepose),
               "En cours -> Rapport déposé");
    v.verifier(transitionAutorisee(EtatStage::RapportDepose, EtatStage::Soutenu),
               "Rapport déposé -> Soutenu");
    v.verifier(transitionAutorisee(EtatStage::Soutenu, EtatStage::Valide), "Soutenu -> Validé");

    v.verifier(!transitionAutorisee(EtatStage::Propose, EtatStage::EnCours),
               "saut Proposé -> En cours interdit");
    v.verifier(!transitionAutorisee(EtatStage::EnCours, EtatStage::Propose),
               "retour arrière interdit");
    v.verifier(!transitionAutorisee(EtatStage::EnCours, EtatStage::EnCours),
               "rester dans le même état n'est pas une transition");
    v.verifier(!etatSuivant(EtatStage::Valide).has_value(), "« Validé » est un état final");

    v.verifier(etatDepuisLibelle("Rapport déposé") == EtatStage::RapportDepose &&
                   !etatDepuisLibelle("n'importe quoi").has_value(),
               "retrouver un état par son libellé");

    std::ostringstream flux;
    flux << EtatStage::ConventionSignee;
    v.verifier(flux.str() == "Convention signée", "operator<< affiche le libellé de l'état");
}

void testStage(Verificateur &v) {
    v.groupe("Stage");

    Stage s{"STG-9", uin::Matricule{"UIN-2024-001"}, "CONV-1", "Sujet"};
    v.verifier(s.etat() == EtatStage::Propose, "un nouveau stage est « Proposé »");
    s.changerEtat(EtatStage::ConventionSignee);
    v.verifier(s.etat() == EtatStage::ConventionSignee, "transition valide appliquée");

    v.verifierException<TransitionStageInterdite>([&] { s.changerEtat(EtatStage::Soutenu); },
                                                  "saut d'états refusé");
    v.verifier(s.etat() == EtatStage::ConventionSignee, "l'état est inchangé après un refus");
    v.verifierException<DonneeInvalide>([] { Stage{"", uin::Matricule{"UIN-2024-001"}, "C", "S"}; },
                                        "stage sans identifiant refusé");
}

void testServiceStage(Verificateur &v) {
    v.groupe("Service : suivi d'un stage");
    GestionStages g = jeuDeBase();

    g.changerEtatStage("STG-1", EtatStage::ConventionSignee);
    v.verifier(g.chercherStage("STG-1")->etat() == EtatStage::ConventionSignee,
               "changement d'état via le service");

    v.verifierException<TransitionStageInterdite>(
        [&] { g.changerEtatStage("STG-1", EtatStage::RapportDepose); },
        "saut d'état refusé via le service");
    v.verifierException<EntiteIntrouvable>(
        [&] { g.changerEtatStage("STG-404", EtatStage::EnCours); }, "stage inconnu refusé");

    avancerJusqua(g, "STG-1", EtatStage::RapportDepose);
    v.verifierException<TransitionStageInterdite>(
        [&] { g.changerEtatStage("STG-1", EtatStage::Soutenu); },
        "« Soutenu » refusé tant qu'aucune soutenance n'est planifiée");

    g.planifierSoutenance("SOUT-1", "STG-1", Date{"2025-07-10"}, Heure{"09:00"}, 45, "SAL-001",
                          "ENS-001", "ENS-004");
    g.changerEtatStage("STG-1", EtatStage::Soutenu);
    g.changerEtatStage("STG-1", EtatStage::Valide);
    v.verifier(g.chercherStage("STG-1")->etat() == EtatStage::Valide,
               "cycle complet jusqu'à « Validé »");

    v.verifierException<uin::ConflitDonnees>(
        [&] {
            g.ajouterStage(Stage{"STG-X", uin::Matricule{"UIN-2024-001"}, "CONV-1", "Doublon"});
        },
        "deux stages pour une même convention refusés");
    v.verifierException<DonneeInvalide>(
        [&] {
            g.ajouterStage(Stage{"STG-Y", uin::Matricule{"UIN-2024-003"}, "CONV-2", "Incohérent"});
        },
        "stage dont l'étudiant diffère de la convention refusé");
}

MembreJury membre(std::string code, RoleJury role, uin::Grade grade) {
    return MembreJury{std::move(code), role, grade};
}

void testJury(Verificateur &v) {
    v.groupe("Jury");
    using uin::Grade;

    const Jury jury{"JUR-T", membre("ENS-001", RoleJury::President, Grade::Professeur),
                    membre("ENS-004", RoleJury::Rapporteur, Grade::MaitreAssistant),
                    membre("ENS-002", RoleJury::Encadrant, Grade::MaitreDeConferences),
                    Grade::MaitreDeConferences};
    v.verifier(jury.membres().size() == 3 && jury.contient("ENS-004") && !jury.contient("ENS-005"),
               "jury valide : trois membres");

    v.verifierException<JuryInvalide>(
        [] {
            Jury{"JUR-T", membre("ENS-003", RoleJury::President, Grade::MaitreAssistant),
                 membre("ENS-004", RoleJury::Rapporteur, Grade::MaitreAssistant),
                 membre("ENS-002", RoleJury::Encadrant, Grade::MaitreDeConferences),
                 Grade::MaitreDeConferences};
        },
        "président de grade insuffisant refusé");
    v.verifierException<JuryInvalide>(
        [] {
            Jury{"JUR-T", membre("ENS-001", RoleJury::President, Grade::Professeur),
                 membre("ENS-001", RoleJury::Rapporteur, Grade::Professeur),
                 membre("ENS-002", RoleJury::Encadrant, Grade::MaitreDeConferences),
                 Grade::MaitreDeConferences};
        },
        "même personne président et rapporteur refusée (conflit d'intérêts)");
    v.verifierException<JuryInvalide>(
        [] {
            Jury{"JUR-T", membre("ENS-001", RoleJury::President, Grade::Professeur),
                 membre("ENS-004", RoleJury::Rapporteur, Grade::MaitreAssistant),
                 membre("ENS-001", RoleJury::Encadrant, Grade::Professeur),
                 Grade::MaitreDeConferences};
        },
        "président qui est aussi l'encadrant refusé");
    v.verifierException<JuryInvalide>(
        [] {
            Jury{"JUR-T", membre("ENS-001", RoleJury::Rapporteur, Grade::Professeur),
                 membre("ENS-004", RoleJury::Rapporteur, Grade::MaitreAssistant),
                 membre("ENS-002", RoleJury::Encadrant, Grade::MaitreDeConferences),
                 Grade::MaitreDeConferences};
        },
        "rôle incohérent avec la position refusé");

    GestionStages g = jeuDeBase();
    const Jury compose = g.composerJury("STG-1", "ENS-001", "ENS-004");
    v.verifier(compose.encadrant().codeEnseignant == "ENS-002" &&
                   compose.president().grade == Grade::Professeur,
               "composerJury reprend l'encadrant de la convention et les grades du référentiel");

    v.verifierException<JuryInvalide>([&] { (void)g.composerJury("STG-1", "ENS-002", "ENS-004"); },
                                      "l'encadrant de la convention ne peut pas présider");
    v.verifierException<JuryInvalide>([&] { (void)g.composerJury("STG-1", "ENS-006", "ENS-004"); },
                                      "un assistant ne peut pas présider");
    v.verifierException<EntiteIntrouvable>(
        [&] { (void)g.composerJury("STG-1", "ENS-999", "ENS-004"); }, "enseignant inconnu refusé");
}

} // namespace

int main() {
    Verificateur v;
    testEtats(v);
    testStage(v);
    testServiceStage(v);
    testJury(v);
    return v.bilan("test_stages_suivi");
}
