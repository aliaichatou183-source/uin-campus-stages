#pragma once

// Mini-outillage de test commun aux quatre exécutables (aucune bibliothèque externe).
// Chaque exécutable crée un Verificateur dans main(), lui passe les groupes de tests, puis
// renvoie bilan() : code 0 si tout passe, 1 sinon (c'est ce que CTest observe).

#include "uincampus/stages/stages.hpp"

#include <exception>
#include <iostream>
#include <string>
#include <string_view>

namespace uin::stages::tests {

class Verificateur {
  public:
    /// Vérifie une condition.
    void verifier(bool condition, std::string_view description) {
        ++total_;
        if (condition) {
            std::cout << "  [OK]     " << description << '\n';
        } else {
            ++echecs_;
            std::cout << "  [ÉCHEC]  " << description << '\n';
        }
    }

    /// Vérifie que `action` lève une exception de type E (cas d'erreur attendu).
    template <typename E, typename F>
    void verifierException(F &&action, std::string_view description) {
        ++total_;
        try {
            action();
            ++echecs_;
            std::cout << "  [ÉCHEC]  " << description << " (aucune exception levée)\n";
        } catch (const E &e) {
            std::cout << "  [OK]     " << description << "  -> erreur attendue : " << e.what()
                      << '\n';
        } catch (const std::exception &e) {
            ++echecs_;
            std::cout << "  [ÉCHEC]  " << description << " (mauvais type d'exception : " << e.what()
                      << ")\n";
        }
    }

    void groupe(std::string_view titre) const {
        std::cout << "\n== " << titre << " ==\n";
    }

    /// Affiche le résumé et renvoie le code de sortie du programme.
    [[nodiscard]] int bilan(std::string_view nom) const {
        std::cout << "\n"
                  << nom << " : " << (total_ - echecs_) << "/" << total_
                  << " vérifications réussies\n";
        return echecs_ == 0 ? 0 : 1;
    }

  private:
    int total_{0};
    int echecs_{0};
};

// Jeu d'essai commun : 5 enseignants, 3 étudiants, 1 organisme, 1 tuteur, 2 salles,
// 2 conventions et 2 stages (état « Proposé »).
//   ENS-001 Professeur, ENS-002 Maître de conférences, ENS-003 et ENS-004 Maîtres-assistants,
//   ENS-005 Professeur, ENS-006 Assistant.
inline GestionStages jeuDeBase() {
    GestionStages g; // grade minimal du président : maître de conférences

    const auto enseignant = [](std::string nom, uin::Grade grade) {
        return uin::Enseignant{uin::EtatCivil{std::move(nom), "Prof"}, grade, "Informatique"};
    };
    g.enregistrerEnseignant("ENS-001", enseignant("Diallo", uin::Grade::Professeur));
    g.enregistrerEnseignant("ENS-002", enseignant("Mounkaila", uin::Grade::MaitreDeConferences));
    g.enregistrerEnseignant("ENS-003", enseignant("Souley", uin::Grade::MaitreAssistant));
    g.enregistrerEnseignant("ENS-004", enseignant("Hamidou", uin::Grade::MaitreAssistant));
    g.enregistrerEnseignant("ENS-005", enseignant("Garba", uin::Grade::Professeur));
    g.enregistrerEnseignant("ENS-006", enseignant("Issa", uin::Grade::Assistant));

    g.enregistrerEtudiant(uin::Matricule{"UIN-2024-001"}, "Aicha Moussa");
    g.enregistrerEtudiant(uin::Matricule{"UIN-2024-002"}, "Oumar Abdou");
    g.enregistrerEtudiant(uin::Matricule{"UIN-2024-003"}, "Fatima Zara");

    g.declarerSalle("Salle A");
    g.declarerSalle("Salle B");

    g.ajouterOrganisme(Organisme{"ORG-1", "Niger Telecom", "Niamey", "Télécoms"});
    g.ajouterTuteur(Tuteur{"TUT-1", "Boubacar", "Ali", "Ingénieur réseau", "ORG-1"});

    g.ajouterConvention(ConventionStage{"CONV-1", uin::Matricule{"UIN-2024-001"}, "ORG-1", "TUT-1",
                                        "ENS-002", Date{"2025-03-03"}, Date{"2025-06-27"},
                                        "Supervision réseau"});
    g.ajouterConvention(ConventionStage{"CONV-2", uin::Matricule{"UIN-2024-002"}, "ORG-1", "TUT-1",
                                        "ENS-003", Date{"2025-03-03"}, Date{"2025-06-27"},
                                        "Application mobile"});

    g.ajouterStage(Stage{"STG-1", uin::Matricule{"UIN-2024-001"}, "CONV-1", "Supervision réseau"});
    g.ajouterStage(Stage{"STG-2", uin::Matricule{"UIN-2024-002"}, "CONV-2", "Application mobile"});
    return g;
}

/// Fait avancer un stage jusqu'à l'état demandé en suivant les transitions autorisées.
/// (Le passage à « Soutenu » exige une soutenance : le jeu de test doit la planifier avant.)
inline void avancerJusqua(GestionStages &g, std::string_view idStage, EtatStage cible) {
    while (g.chercherStage(idStage)->etat() != cible) {
        g.changerEtatStage(idStage, *etatSuivant(g.chercherStage(idStage)->etat()));
    }
}

} // namespace uin::stages::tests
