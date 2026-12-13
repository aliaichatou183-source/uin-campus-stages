#include "demo.hpp"

#include <utility>

namespace uin::stages::app {

namespace {

uin::Enseignant enseignant(std::string nom, std::string prenom, uin::Grade grade,
                           std::string specialite) {
    return uin::Enseignant{uin::EtatCivil{std::move(nom), std::move(prenom)}, grade,
                           std::move(specialite)};
}

} // namespace

// Tous les identifiants sont générés par GestionStages : ENS-001.., UIN-2024-001.., ORG-001..
void remplirDemonstration(GestionStages &g) {
    using uin::Grade;

    const auto adamou =
        g.creerEnseignant(enseignant("Adamou", "Salamatou", Grade::Professeur, "Réseaux"));
    const auto mamane = g.creerEnseignant(
        enseignant("Mamane", "Ibrahim", Grade::MaitreDeConferences, "Génie logiciel"));
    const auto oumarou = g.creerEnseignant(
        enseignant("Oumarou", "Hadiza", Grade::MaitreAssistant, "Bases de données"));
    const auto seydou =
        g.creerEnseignant(enseignant("Seydou", "Moussa", Grade::MaitreAssistant, "Cybersécurité"));
    g.creerEnseignant(enseignant("Illiassou", "Rakia", Grade::Professeur, "Systèmes embarqués"));
    g.creerEnseignant(enseignant("Abdou", "Nafissa", Grade::Assistant, "Programmation"));

    const auto amina = g.creerEtudiant("Amina Boukari", 2024);
    const auto ousmane = g.creerEtudiant("Ousmane Hassane", 2024);
    const auto mariama = g.creerEtudiant("Mariama Soumana", 2024);
    g.creerEtudiant("Idrissa Yacouba", 2024);

    const auto amphi = g.declarerSalle("Amphi 1");
    g.declarerSalle("Salle 12");

    const auto reseau =
        g.creerOrganisme("Société Réseau Sahel", "Niamey, Plateau", "Télécommunications");
    const auto agence =
        g.creerOrganisme("Agence Numérique du Niger", "Niamey, Koira Kano", "Administration");
    const auto aissa = g.creerTuteur("Garba", "Aïssa", "Ingénieure réseau", reseau);
    const auto abdoul = g.creerTuteur("Laouali", "Abdoul", "Chef de projet", agence);
    g.creerOffre(reseau, "Supervision réseau", "Mise en place d'outils de supervision", 12);
    g.creerOffre(agence, "Portail de services", "Développement web", 10);

    const Date debut{"2025-03-03"};
    const Date fin{"2025-06-27"};
    const auto conv1 = g.creerConvention(amina, reseau, aissa, mamane, debut, fin,
                                         "Supervision d'un réseau d'entreprise");
    const auto conv2 = g.creerConvention(ousmane, agence, abdoul, oumarou, debut, fin,
                                         "Portail de services en ligne");
    const auto conv3 =
        g.creerConvention(mariama, reseau, aissa, seydou, debut, fin, "Audit de sécurité");

    const auto stage1 = g.creerStage(conv1);
    const auto stage2 = g.creerStage(conv2);
    g.creerStage(conv3);

    // Stage 1 : rapport déposé et soutenance planifiée ; stage 2 : en cours ; stage 3 : proposé.
    g.changerEtatStage(stage1, EtatStage::ConventionSignee);
    g.changerEtatStage(stage1, EtatStage::EnCours);
    g.changerEtatStage(stage1, EtatStage::RapportDepose);
    g.changerEtatStage(stage2, EtatStage::ConventionSignee);
    g.changerEtatStage(stage2, EtatStage::EnCours);

    g.creerSoutenance(stage1, Date{"2025-07-10"}, Heure{"09:00"}, 45, amphi, adamou, seydou);
}

} // namespace uin::stages::app
