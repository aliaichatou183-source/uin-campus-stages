// Tests du Membre 3 : soutenances, salles, conflits de planning (STG-05).

#include "outils_test.hpp"

#include <sstream>

using namespace uin::stages;
using namespace uin::stages::tests;

namespace {

// Jeu d'essai : STG-1 (encadrant ENS-002) et STG-2 (encadrant ENS-003) sont « Convention signée ».
GestionStages jeuPlanifiable() {
    GestionStages g = jeuDeBase();
    g.changerEtatStage("STG-1", EtatStage::ConventionSignee);
    g.changerEtatStage("STG-2", EtatStage::ConventionSignee);
    return g;
}

void testHeures(Verificateur &v) {
    v.groupe("Heures");
    v.verifier(Heure{"09:30"}.minutes() == 570 && Heure{"09:30"} < Heure{"14:00"},
               "heures comparables");

    std::ostringstream flux;
    flux << Heure{"08:05"};
    v.verifier(flux.str() == "08:05", "operator<< affiche HH:MM");
    v.verifierException<DonneeInvalide>([] { Heure{"25:00"}; }, "heure 25:00 refusée");
    v.verifierException<DonneeInvalide>([] { Heure{"9h30"}; }, "mauvais format d'heure refusé");
}

void testSoutenance(Verificateur &v) {
    v.groupe("Soutenance");
    GestionStages g = jeuPlanifiable();
    const Jury jury = g.composerJury("STG-1", "ENS-001", "ENS-004");

    const Soutenance s{"S1", "STG-1", Date{"2025-07-10"}, Heure{"09:00"}, 45, "SAL-001", jury};
    v.verifier(s.heureFin() == Heure{"09:45"}, "heure de fin calculée");

    const Soutenance suivante{"S2",      "STG-2", Date{"2025-07-10"}, Heure{"09:45"}, 45,
                              "SAL-001", jury};
    const Soutenance chevauchante{"S3",      "STG-2", Date{"2025-07-10"}, Heure{"09:30"}, 45,
                                  "SAL-001", jury};
    const Soutenance autreJour{"S4",      "STG-2", Date{"2025-07-11"}, Heure{"09:00"}, 45,
                               "SAL-001", jury};
    v.verifier(!s.chevauche(suivante), "deux soutenances à la suite ne se chevauchent pas");
    v.verifier(s.chevauche(chevauchante), "créneaux qui se recoupent détectés");
    v.verifier(!s.chevauche(autreJour), "jours différents : pas de chevauchement");

    v.verifierException<DonneeInvalide>(
        [&] { Soutenance{"S5", "STG-1", Date{"2025-07-10"}, Heure{"09:00"}, 0, "SAL-001", jury}; },
        "durée nulle refusée");
    v.verifierException<DonneeInvalide>(
        [&] { Soutenance{"S6", "STG-1", Date{"2025-07-10"}, Heure{"23:30"}, 60, "SAL-001", jury}; },
        "soutenance qui dépasse minuit refusée");
}

void testPlanning(Verificateur &v) {
    v.groupe("Planification et conflits");
    GestionStages g = jeuPlanifiable();

    g.planifierSoutenance("S1", "STG-1", Date{"2025-07-10"}, Heure{"09:00"}, 60, "SAL-001",
                          "ENS-001", "ENS-004");
    v.verifier(g.planificateur().soutenances().size() == 1, "première soutenance planifiée");

    // STG-2 : encadrant ENS-003. Jury (ENS-005, ENS-004) partage ENS-004 avec S1.
    v.verifierException<ConflitSoutenance>(
        [&] {
            g.planifierSoutenance("S2", "STG-2", Date{"2025-07-10"}, Heure{"09:30"}, 60, "SAL-001",
                                  "ENS-005", "ENS-006");
        },
        "même salle au même moment refusée");

    v.verifierException<ConflitSoutenance>(
        [&] {
            g.planifierSoutenance("S2", "STG-2", Date{"2025-07-10"}, Heure{"09:30"}, 60, "SAL-002",
                                  "ENS-005", "ENS-004");
        },
        "membre du jury (ENS-004) déjà pris à la même heure refusé");

    v.verifier(g.planificateur().soutenances().size() == 1, "agenda inchangé après les refus");

    v.verifierException<DonneeInvalide>(
        [&] {
            g.planifierSoutenance("S2", "STG-2", Date{"2025-07-10"}, Heure{"14:00"}, 60, "SAL-999",
                                  "ENS-005", "ENS-004");
        },
        "salle non déclarée refusée");

    g.planifierSoutenance("S2", "STG-2", Date{"2025-07-10"}, Heure{"10:00"}, 60, "SAL-001",
                          "ENS-005", "ENS-004");
    v.verifier(
        g.planificateur().soutenances().size() == 2,
        "soutenance enchaînée juste après la précédente acceptée (même salle, même rapporteur)");

    v.verifierException<uin::ConflitDonnees>(
        [&] {
            g.planifierSoutenance("S3", "STG-2", Date{"2025-07-12"}, Heure{"10:00"}, 60, "SAL-002",
                                  "ENS-005", "ENS-004");
        },
        "deuxième soutenance pour un même stage refusée");

    const auto agenda = g.planificateur().agendaSalle("SAL-001");
    v.verifier(agenda.size() == 2 && agenda[0].id() == "S1" && agenda[1].id() == "S2",
               "agenda d'une salle trié par heure");
    v.verifier(g.planificateur().agendaMembre("ENS-004").size() == 2, "agenda d'un enseignant");
}

void testDisponibilites(Verificateur &v) {
    v.groupe("Disponibilités");
    GestionStages g = jeuPlanifiable();
    g.planifierSoutenance("S1", "STG-1", Date{"2025-07-10"}, Heure{"09:00"}, 60, "SAL-001",
                          "ENS-001", "ENS-004");

    const Jury jury = g.composerJury("STG-2", "ENS-005", "ENS-004");
    const Soutenance memeSalle{"X1",
                               "STG-2",
                               Date{"2025-07-10"},
                               Heure{"09:30"},
                               30,
                               "SAL-001",
                               g.composerJury("STG-2", "ENS-005", "ENS-006")};
    const Soutenance memeJury{"X2",      "STG-2", Date{"2025-07-10"}, Heure{"09:30"}, 30,
                              "SAL-002", jury};
    const Soutenance libre{"X3", "STG-2", Date{"2025-07-10"}, Heure{"11:00"}, 30, "SAL-001", jury};

    const PlanificateurSoutenances &p = g.planificateur();
    v.verifier(!p.salleDisponible(memeSalle) && p.juryDisponible(memeSalle),
               "salle occupée, jury libre");
    v.verifier(p.salleDisponible(memeJury) && !p.juryDisponible(memeJury),
               "salle libre, rapporteur occupé");
    v.verifier(p.salleDisponible(libre) && p.juryDisponible(libre), "créneau libre");

    g.annulerSoutenance("S1");
    v.verifier(g.planificateur().soutenances().empty(), "soutenance annulée");
    g.planifierSoutenance("S1bis", "STG-1", Date{"2025-07-10"}, Heure{"09:00"}, 60, "SAL-001",
                          "ENS-001", "ENS-004");
    v.verifier(g.planificateur().soutenances().size() == 1,
               "le créneau libéré peut être reprogrammé");
    v.verifierException<EntiteIntrouvable>([&] { g.annulerSoutenance("S404"); },
                                           "annulation d'une soutenance inconnue refusée");
}

void testSalles(Verificateur &v) {
    v.groupe("Salles : identifiants générés, liste, salles libres");
    GestionStages g = jeuPlanifiable(); // SAL-001 « Salle A » et SAL-002 « Salle B »

    v.verifier(g.planificateur().salles().size() == 2 &&
                   g.planificateur().salles().at("SAL-001").nom() == "Salle A" &&
                   g.planificateur().salles().at("SAL-002").nom() == "Salle B",
               "la liste des salles enregistrées donne identifiant et nom");
    v.verifier(g.declarerSalle("Amphi 1") == "SAL-003" && g.planificateur().salles().size() == 3,
               "une nouvelle salle reçoit l'identifiant suivant et apparaît dans la liste");

    v.verifierException<uin::ConflitDonnees>([&] { g.declarerSalle("Amphi 1"); },
                                             "deux salles de même nom refusées");
    v.verifierException<DonneeInvalide>([&] { g.declarerSalle("  "); }, "salle sans nom refusée");
    v.verifierException<uin::ConflitDonnees>([&] { g.ajouterSalle(Salle{"SAL-001", "Autre"}); },
                                             "identifiant de salle en double refusé");

    g.planifierSoutenance("S1", "STG-1", Date{"2025-07-10"}, Heure{"09:00"}, 60, "SAL-001",
                          "ENS-001", "ENS-004");
    const Date jour{"2025-07-10"};
    const auto libres = g.planificateur().sallesDisponibles(jour, Heure{"09:30"}, 30);
    v.verifier(libres.size() == 2 && libres[0].id() == "SAL-002" && libres[1].id() == "SAL-003",
               "salles libres : la salle occupée est exclue");
    v.verifier(
        g.planificateur().sallesDisponibles(jour, Heure{"10:00"}, 30).size() == 3,
        "salles libres : un créneau qui commence à la fin de l'occupation les trouve toutes");
    v.verifier(g.planificateur().sallesDisponibles(Date{"2025-07-11"}, Heure{"09:30"}, 30).size() ==
                   3,
               "salles libres : un autre jour, toutes sont libres");
}

void testEtatRequis(Verificateur &v) {
    v.groupe("Condition sur l'état du stage");
    GestionStages g = jeuDeBase(); // stages encore « Proposé »
    v.verifierException<ConflitSoutenance>(
        [&] {
            g.planifierSoutenance("S1", "STG-1", Date{"2025-07-10"}, Heure{"09:00"}, 60, "SAL-001",
                                  "ENS-001", "ENS-004");
        },
        "pas de soutenance tant que la convention n'est pas signée");
}

} // namespace

int main() {
    Verificateur v;
    testHeures(v);
    testSoutenance(v);
    testPlanning(v);
    testDisponibilites(v);
    testSalles(v);
    testEtatRequis(v);
    return v.bilan("test_stages_soutenances");
}
