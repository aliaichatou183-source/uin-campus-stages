// Tests de la génération automatique des identifiants (aucun identifiant n'est saisi).

#include "outils_test.hpp"

#include <set>

using namespace uin::stages;
using namespace uin::stages::tests;

namespace {

uin::Enseignant enseignant(std::string nom, uin::Grade grade) {
    return uin::Enseignant{uin::EtatCivil{std::move(nom), "Prof"}, grade, "Informatique"};
}

void testFormat(Verificateur &v) {
    v.groupe("Format et numérotation");
    v.verifier(formaterIdentifiant("ORG", 1) == "ORG-001" &&
                   formaterIdentifiant("STG", 1234) == "STG-1234",
               "format PREFIXE-NNN (3 chiffres minimum)");
    v.verifier(numeroIdentifiant("ORG", "ORG-042") == 42u && !numeroIdentifiant("ORG", "TUT-042") &&
                   !numeroIdentifiant("ORG", "ORG-4x2") && !numeroIdentifiant("ORG", "ORG-") &&
                   !numeroIdentifiant("ORG", "ORG042"),
               "lecture du numéro d'un identifiant, formes invalides ignorées");

    const std::vector<std::string> existants{"ORG-001", "ORG-007", "TUT-099", "ORG-abc"};
    v.verifier(prochainIdentifiant("ORG", existants) == "ORG-008" &&
                   prochainIdentifiant("TUT", existants) == "TUT-100" &&
                   prochainIdentifiant("OFF", existants) == "OFF-001",
               "le suivant est le plus grand numéro existant + 1, par préfixe");
}

void testSequence(Verificateur &v) {
    v.groupe("Création en chaîne : tout est généré par le système");
    GestionStages g;

    const auto ens1 = g.creerEnseignant(enseignant("Diallo", uin::Grade::Professeur));
    const auto ens2 = g.creerEnseignant(enseignant("Souley", uin::Grade::MaitreAssistant));
    const auto ens3 = g.creerEnseignant(enseignant("Garba", uin::Grade::Professeur));
    v.verifier(ens1 == "ENS-001" && ens2 == "ENS-002" && ens3 == "ENS-003",
               "codes d'enseignants ENS-001, 002, 003");

    const auto etu = g.creerEtudiant("Aicha Moussa", 2025);
    v.verifier(etu.texte() == "UIN-2025-001" &&
                   g.creerEtudiant("Oumar Abdou", 2025).texte() == "UIN-2025-002",
               "matricules UIN-2025-001, 002 (générateur du noyau)");
    v.verifier(g.creerEtudiant("Fatima Zara", 2026).texte() == "UIN-2026-001",
               "la numérotation repart de 001 pour une nouvelle année");
    g.enregistrerEtudiant(uin::Matricule{"UIN-2025-009"}, "Importé du noyau");
    v.verifier(g.creerEtudiant("Moussa Ali", 2025).texte() == "UIN-2025-010",
               "la numérotation continue après le plus grand matricule existant");

    const auto salle = g.declarerSalle("Amphi 1");
    const auto org = g.creerOrganisme("Niger Telecom", "Niamey", "Télécoms");
    const auto tut = g.creerTuteur("Boubacar", "Ali", "Ingénieur", org);
    const auto offre = g.creerOffre(org, "Stage réseau", "", 10);
    const auto conv =
        g.creerConvention(etu, org, tut, ens2, Date{"2025-03-03"}, Date{"2025-06-27"}, "Sujet");
    const auto stage = g.creerStage(conv);
    v.verifier(salle == "SAL-001" && org == "ORG-001" && tut == "TUT-001" && offre == "OFF-001" &&
                   conv == "CONV-001" && stage == "STG-001",
               "SAL-001, ORG-001, TUT-001, OFF-001, CONV-001, STG-001");

    g.changerEtatStage(stage, EtatStage::ConventionSignee);
    const Jury apercu = g.composerJury(stage, ens1, ens3);
    const auto sout =
        g.creerSoutenance(stage, Date{"2025-07-10"}, Heure{"09:00"}, 45, salle, ens1, ens3);
    const auto planifiee = g.planificateur().chercher(sout);
    v.verifier(sout == "SOUT-001" && planifiee->jury().id() == "JUR-001",
               "soutenance SOUT-001 et son jury JUR-001");
    v.verifier(apercu.id() == "JUR-001", "l'aperçu d'un jury annonce l'identifiant qu'il aura");
    v.verifier(g.composerJury(stage, ens1, ens3).id() == "JUR-002",
               "l'aperçu suivant annonce le jury suivant (rien n'a été consommé)");
}

void testUnicite(Verificateur &v) {
    v.groupe("Unicité et robustesse");

    GestionStages g;
    std::set<Identifiant> identifiants;
    for (int i{0}; i < 60; ++i) {
        identifiants.insert(g.creerOrganisme("Organisme " + std::to_string(i), "", ""));
    }
    v.verifier(identifiants.size() == 60 && g.organismes().size() == 60,
               "60 organismes : 60 identifiants distincts");

    GestionStages h;
    h.ajouterOrganisme(Organisme{"ORG-001", "A", "", ""});
    h.ajouterOrganisme(Organisme{"ORG-005", "B", "", ""});
    h.ajouterOrganisme(Organisme{"AUTRE", "C", "", ""});
    v.verifier(h.creerOrganisme("D", "", "") == "ORG-006",
               "l'identifiant généré ne peut pas entrer en collision avec un identifiant existant");

    v.verifierException<EntiteIntrouvable>([&] { h.creerTuteur("A", "B", "Chef", "ORG-404"); },
                                           "création refusée si l'organisme n'existe pas");
    v.verifier(h.creerTuteur("A", "B", "Chef", "ORG-001") == "TUT-001",
               "un échec ne consomme pas d'identifiant");

    v.verifierException<DonneeInvalide>([&] { h.creerEtudiant("   ", 2025); },
                                        "étudiant sans nom refusé");
    v.verifierException<DonneeInvalide>([&] { h.creerOrganisme("  ", "", ""); },
                                        "organisme sans nom refusé");
    v.verifierException<EntiteIntrouvable>([&] { h.creerStage("CONV-404"); },
                                           "stage d'une convention inconnue refusé");
}

} // namespace

int main() {
    Verificateur v;
    testFormat(v);
    testSequence(v);
    testUnicite(v);
    return v.bilan("test_stages_identifiants");
}
