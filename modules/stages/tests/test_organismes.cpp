// Tests du Membre 1 : organismes, offres, tuteurs, conventions (STG-01, STG-02) + dates.

#include "outils_test.hpp"

#include <sstream>

using namespace uin::stages;
using namespace uin::stages::tests;

namespace {

void testDates(Verificateur &v) {
    v.groupe("Dates");
    const Date a{"2025-03-03"};
    const Date b{"2025-06-27"};
    v.verifier(a < b && a != b && a == Date{"2025-03-03"},
               "les dates se comparent chronologiquement");

    std::ostringstream flux;
    flux << a;
    v.verifier(flux.str() == "2025-03-03", "operator<< affiche AAAA-MM-JJ");

    v.verifier(Date{"2024-02-29"}.texte() == "2024-02-29",
               "29 février d'une année bissextile accepté");
    v.verifierException<DonneeInvalide>([] { Date{"2025-02-30"}; }, "30 février refusé");
    v.verifierException<DonneeInvalide>([] { Date{"03/03/2025"}; },
                                        "mauvais format de date refusé");
    v.verifier(!Date::essayer("abcd-ef-gh").has_value(),
               "Date::essayer renvoie nullopt si invalide");
}

void testOrganisme(Verificateur &v) {
    v.groupe("Organisme, offre, tuteur");

    Organisme o{"ORG-9", "Orange Niger", "Niamey", "Télécoms"};
    v.verifier(o.id() == "ORG-9" && o.nom() == "Orange Niger", "création d'un organisme valide");
    o.modifierCoordonnees("Zone industrielle");
    v.verifier(o.adresse() == "Zone industrielle", "modification de l'adresse");
    v.verifierException<DonneeInvalide>([] { Organisme{"ORG-X", "   ", "", ""}; },
                                        "organisme sans nom refusé");

    OffreStage offre{"OFF-1", "ORG-9", "Stage réseau", "Description", 12};
    v.verifier(offre.dureeSemaines() == 12 && offre.intitule() == "Stage réseau",
               "création d'une offre valide");
    v.verifierException<DonneeInvalide>([] { OffreStage{"OFF-2", "ORG-9", "Stage", "", 0}; },
                                        "offre de durée nulle refusée");

    Tuteur t{"TUT-9", "Boubacar", "Ali", "Ingénieur", "ORG-9"};
    const uin::Personne &personne = t; // tuteur utilisé via la classe abstraite du noyau
    v.verifier(personne.nomComplet() == "Ali Boubacar" && personne.statut() == "Tuteur d'organisme",
               "le tuteur est une uin::Personne (nomComplet, statut polymorphes)");
    v.verifierException<DonneeInvalide>([] { Tuteur{"TUT-X", "", "Ali", "Ingénieur", "ORG-9"}; },
                                        "tuteur sans nom refusé");
}

void testConvention(Verificateur &v) {
    v.groupe("Convention de stage");

    const ConventionStage c{"CONV-9",
                            uin::Matricule{"UIN-2024-001"},
                            "ORG-1",
                            "TUT-1",
                            "ENS-002",
                            Date{"2025-03-03"},
                            Date{"2025-06-27"},
                            "Sujet"};
    v.verifier(c.sujet() == "Sujet" && c.dateDebut() < c.dateFin(), "convention valide");

    v.verifierException<DonneeInvalide>(
        [] {
            ConventionStage{"C",
                            uin::Matricule{"UIN-2024-001"},
                            "ORG-1",
                            "TUT-1",
                            "ENS-002",
                            Date{"2025-06-27"},
                            Date{"2025-03-03"},
                            "Sujet"};
        },
        "convention dont la fin précède le début refusée");
    v.verifierException<DonneeInvalide>(
        [] {
            ConventionStage{"C",
                            uin::Matricule{"UIN-2024-001"},
                            "ORG-1",
                            "TUT-1",
                            "ENS-002",
                            Date{"2025-03-03"},
                            Date{"2025-03-03"},
                            "Sujet"};
        },
        "convention d'un jour de durée nulle refusée");
}

void testService(Verificateur &v) {
    v.groupe("Service : références et unicité");
    GestionStages g = jeuDeBase();

    v.verifier(g.organismes().size() == 1 && g.tuteurs().size() == 1 && g.conventions().size() == 2,
               "jeu d'essai chargé");

    v.verifierException<uin::ConflitDonnees>(
        [&] { g.ajouterOrganisme(Organisme{"ORG-1", "Doublon", "", ""}); },
        "identifiant d'organisme en double refusé");
    v.verifierException<EntiteIntrouvable>(
        [&] { g.ajouterOffre(OffreStage{"OFF-1", "ORG-INCONNU", "Stage", "", 8}); },
        "offre d'un organisme inconnu refusée");
    v.verifierException<EntiteIntrouvable>(
        [&] { g.ajouterTuteur(Tuteur{"TUT-2", "A", "B", "Chef", "ORG-INCONNU"}); },
        "tuteur d'un organisme inconnu refusé");

    g.ajouterOrganisme(Organisme{"ORG-2", "Autre structure", "", ""});
    g.ajouterOffre(OffreStage{"OFF-1", "ORG-2", "Stage dev", "", 10});
    v.verifier(g.offres().size() == 1, "offre ajoutée à un organisme existant");

    v.verifierException<DonneeInvalide>(
        [&] {
            g.ajouterConvention(ConventionStage{"CONV-3", uin::Matricule{"UIN-2024-003"}, "ORG-2",
                                                "TUT-1", "ENS-002", Date{"2025-03-03"},
                                                Date{"2025-06-27"}, "Sujet"});
        },
        "tuteur appartenant à un autre organisme refusé");
    v.verifierException<uin::ConflitDonnees>(
        [&] {
            g.ajouterConvention(ConventionStage{"CONV-4", uin::Matricule{"UIN-2024-001"}, "ORG-1",
                                                "TUT-1", "ENS-002", Date{"2025-03-03"},
                                                Date{"2025-06-27"}, "Autre sujet"});
        },
        "second stage pour un même étudiant refusé");
    v.verifierException<EntiteIntrouvable>(
        [&] {
            g.ajouterConvention(ConventionStage{"CONV-5", uin::Matricule{"UIN-2024-777"}, "ORG-1",
                                                "TUT-1", "ENS-002", Date{"2025-03-03"},
                                                Date{"2025-06-27"}, "Sujet"});
        },
        "étudiant inconnu refusé");
    v.verifierException<EntiteIntrouvable>(
        [&] {
            g.ajouterConvention(ConventionStage{"CONV-6", uin::Matricule{"UIN-2024-003"}, "ORG-1",
                                                "TUT-1", "ENS-999", Date{"2025-03-03"},
                                                Date{"2025-06-27"}, "Sujet"});
        },
        "encadrant inconnu refusé");

    g.ajouterConvention(ConventionStage{"CONV-7", uin::Matricule{"UIN-2024-003"}, "ORG-1", "TUT-1",
                                        "ENS-002", Date{"2025-03-03"}, Date{"2025-06-27"},
                                        "Sujet"});
    v.verifier(g.conventions().size() == 3, "convention valide acceptée");
}

} // namespace

int main() {
    Verificateur v;
    testDates(v);
    testOrganisme(v);
    testConvention(v);
    testService(v);
    return v.bilan("test_stages_organismes");
}
