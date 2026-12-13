#include "uincampus/uincampus.hpp"

#include <cstdlib>
#include <exception>
#include <filesystem>
#include <format>
#include <iostream>
#include <memory>
#include <optional>
#include <print>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {

enum class Suite { Continuer, Terminer, Erreur };

struct Options {
    std::optional<std::filesystem::path> fichierDonnees;
    std::optional<std::filesystem::path> fichierCsv;
};

void afficherAide() {
    std::println("Usage : uin-campus [options]");
    std::println("  --version             affiche la version");
    std::println("  --aide                affiche cette aide");
    std::println("  --donnees fichier     charge ou sauvegarde les donnees JSON");
    std::println("  --export-csv fichier  exporte les notes au format CSV");
}

Suite traiterOptions(std::span<char *> arguments, Options &options) {
    for (std::size_t i = 1; i < arguments.size(); ++i) {
        const std::string_view option{arguments[i]};

        if (option == "--version") {
            std::println("{}", uin::informationsConstruction());
            return Suite::Terminer;
        }

        if (option == "--aide") {
            afficherAide();
            return Suite::Terminer;
        }

        if (option == "--donnees" || option == "--export-csv") {
            if (i + 1 >= arguments.size()) {
                std::println(stderr, "Il manque le nom du fichier après {}", option);
                afficherAide();
                return Suite::Erreur;
            }

            const std::filesystem::path chemin{arguments[++i]};

            if (chemin.empty()) {
                std::println(stderr, "Le nom du fichier ne peut pas être vide.");
                return Suite::Erreur;
            }

            if (option == "--donnees") {
                options.fichierDonnees = chemin;
            } else {
                options.fichierCsv = chemin;
            }

            continue;
        }

        std::println(stderr, "Option inconnue : {}", option);
        afficherAide();
        return Suite::Erreur;
    }

    return Suite::Continuer;
}

// -----------------------------------------------------------------------------
// Saisie des personnes
// -----------------------------------------------------------------------------

[[nodiscard]] uin::EtatCivil saisirEtatCivil() {
    return uin::EtatCivil{.nom = uin::lireTexteNonVide(" Nom : "),
                          .prenom = uin::lireTexteNonVide(" Prénom : ")};
}

[[nodiscard]] uin::Grade saisirGrade() {
    std::println("\nGrades disponibles :");
    std::println("  1. Assistant");
    std::println("  2. Maître-assistant");
    std::println("  3. Maître de conférences");
    std::println("  4. Professeur titulaire");

    const int choix = uin::lireEntier(" Grade (1 à 4) : ", 1, 4);

    return static_cast<uin::Grade>(choix - 1);
}

void afficherSignataire(std::string_view role, const uin::Personne &personne) {
    std::println("{:<26}{} ({})", role, personne.nomComplet(), personne.statut());
}

// -----------------------------------------------------------------------------
// Saisie du mode d'évaluation avec la fabrique
// -----------------------------------------------------------------------------

[[nodiscard]] std::unique_ptr<uin::ModeEvaluation> saisirModeEvaluation() {
    std::println("\n Mode d'évaluation :");
    std::println("  1. Examen seul");
    std::println("  2. Contrôle continu + examen");
    std::println("  3. Moyenne de devoirs");

    switch (uin::lireEntier(" Choix (1 à 3) : ", 1, 3)) {
    case 1:
        return uin::creerModeEvaluation({uin::TypeEvaluation::ExamenSeul, 0.4, 0});

    case 2: {
        const int pourcentage =
            uin::lireEntier(" Poids du contrôle continu en % (10 à 90) : ", 10, 90);

        return uin::creerModeEvaluation(
            {uin::TypeEvaluation::ControleContinuEtExamen, pourcentage / 100.0, 0});
    }

    default: {
        const int nombre = uin::lireEntier(" Nombre de devoirs (2 à 10) : ", 2, 10);

        return uin::creerModeEvaluation({uin::TypeEvaluation::MoyenneDesDevoirs, 0.4, nombre});
    }
    }
}

// -----------------------------------------------------------------------------
// Saisie des UE et des notes
// -----------------------------------------------------------------------------

[[nodiscard]] uin::UE saisirUE(int numero) {
    std::println("\nUE {}", numero);

    std::string code = uin::lireTexteNonVide(" Code : ");
    std::string intitule = uin::lireTexteNonVide(" Intitulé : ");

    const int credits = uin::lireEntier(" Crédits (1 à 30) : ", 1, 30);

    const int coefficient =
        uin::lireEntier(" Coefficient (1 à 10, 0 = égal aux crédits) : ", 0, 10);

    auto evaluation = saisirModeEvaluation();

    return uin::UE{std::move(code), std::move(intitule), credits,
                   static_cast<double>(coefficient == 0 ? credits : coefficient),
                   std::move(evaluation)};
}

[[nodiscard]] uin::Note saisirNoteFinale(const uin::UE &ue) {
    const uin::ModeEvaluation &evaluation = ue.evaluation();

    std::vector<uin::Note> epreuves;
    epreuves.reserve(evaluation.nombreEpreuves());

    for (std::size_t k = 0; k < evaluation.nombreEpreuves(); ++k) {
        epreuves.emplace_back(
            uin::lireNote(std::format(" {} — {} : ", ue.code(), evaluation.libelleEpreuve(k))));
    }

    return ue.noteFinale(epreuves);
}

[[nodiscard]] uin::Matricule saisirMatricule(uin::Matricule::Generateur &generateur) {
    while (true) {
        const std::string saisie =
            uin::lireTexte(" Matricule (Entrée = attribution automatique) : ");

        if (saisie.empty()) {
            uin::Matricule attribue = generateur.suivant();
            std::println(" → matricule attribué : {}", attribue);
            return attribue;
        }

        if (uin::Matricule::estValide(saisie)) {
            return uin::Matricule{saisie};
        }

        std::println(" Format attendu : {}-AAAA-NNN (ex. {}-2026-001)", uin::Matricule::prefixe,
                     uin::Matricule::prefixe);
    }
}

// -----------------------------------------------------------------------------
// Saisie de l'ensemble des données
// -----------------------------------------------------------------------------

[[nodiscard]] uin::DonneesUIN saisirDonnees() {
    std::println("UIN-Campus {} — Saisie d'une promotion\n", uin::version());

    uin::Promotion promotion{uin::lireTexteNonVide("Nom de la promotion : ")};

    std::println("\n--- Responsable pédagogique ---");

    uin::Enseignant responsable{saisirEtatCivil(), saisirGrade(),
                                uin::lireTexteNonVide(" Spécialité : ")};

    std::println("\n--- Agent de scolarité ---");

    uin::Administratif agent{saisirEtatCivil(), "Scolarité", uin::lireTexteNonVide(" Fonction : ")};

    // 1. Construction du programme du semestre.
    uin::Semestre semestre{uin::lireTexteNonVide("Nom du semestre (ex. B2 Informatique — S3) : ")};

    const int nbUE = uin::lireEntier("Nombre d'UE (1 à 30) : ", 1, 30);

    for (int i = 1; i <= nbUE; ++i) {
        try {
            semestre.ajouterUE(saisirUE(i));
        } catch (const uin::ConflitDonnees &erreur) {
            std::println(stderr, " {} — UE ignorée", erreur.what());
        }
    }

    std::println("\nProgramme — {} ({} crédits)", semestre.libelle(), semestre.totalCredits());

    for (const auto &ue : semestre.ues()) {
        std::println(" {:<8} {:<30} {:>2} cr. {}", ue->code(), ue->intitule(), ue->credits(),
                     ue->evaluation().description());
    }

    // 2. Nombre d'étudiants.
    const int nbEtudiants = uin::lireEntier("\nNombre d'étudiants (1 à 100) : ", 1, 100);

    // 3. Générateur de matricules.
    const int annee = uin::lireEntier("Année d'inscription (2000 à 2100) : ", 2000, 2100);

    uin::Matricule::Generateur generateur{annee};

    // 4. Saisie des étudiants.
    for (int i = 1; i <= nbEtudiants; ++i) {
        std::println("\nÉtudiant {}", i);

        uin::Etudiant etudiant{{.matricule = saisirMatricule(generateur),
                                .nom = uin::lireTexteNonVide(" Nom : "),
                                .prenom = uin::lireTexteNonVide(" Prénom : ")}};

        for (const auto &ue : semestre.ues()) {
            etudiant.enregistrerResultat(ue, saisirNoteFinale(*ue));
        }

        try {
            promotion.inscrire(std::move(etudiant));
        } catch (const std::invalid_argument &erreur) {
            std::println(stderr, " {} — étudiant ignoré", erreur.what());
        }
    }

    return uin::DonneesUIN{std::move(semestre), std::move(promotion), std::move(responsable),
                           std::move(agent), std::move(generateur)};
}

// -----------------------------------------------------------------------------
// Affichage des relevés et du classement
// -----------------------------------------------------------------------------

void afficherReleve(const uin::Etudiant &etudiant, const uin::Enseignant &responsable,
                    const uin::Administratif &agent) {
    std::println("\n{:=<72}", "");
    std::println("Relevé de notes — {} ({})", etudiant.nomComplet(), etudiant.matricule());
    std::println("{:=<72}", "");

    std::println("{:<8} {:<30} {:>5} {:>8} {:>6} {}", "Code", "Intitulé", "Coef", "Crédits", "Note",
                 "Statut");

    std::println("{:-<72}", "");

    for (const auto &[ue, note] : etudiant.resultats()) {
        std::println("{:<8} {:<30} {:>5} {:>8} {:>6.2f} {}", ue->code(), ue->intitule(),
                     ue->coefficient(), ue->credits(), note,
                     note.estValidante() ? "Validée" : "Non validée");
    }

    std::println("{:-<72}", "");

    if (etudiant.aDesResultats()) {
        const auto &meilleur = etudiant.meilleurResultat();

        std::println("Moyenne : {:.2f}    Crédits : {} / {}", uin::arrondir(etudiant.moyenne()),
                     etudiant.creditsObtenus(), etudiant.creditsInscrits());

        std::println("Mention : {}", etudiant.mention());

        std::println("Meilleur résultat : {} ({:.2f})", meilleur.ue->code(), meilleur.note);
    }

    std::println();
    afficherSignataire("Visa du responsable :", responsable);
    afficherSignataire("Établi par :", agent);
}

void afficherClassement(const uin::Promotion &promotion, const uin::Enseignant &responsable) {
    std::println("\n{:=<64}", "");
    std::println("Classement — {} ({} étudiant(s))", promotion.nom(), promotion.effectif());
    std::println("{:=<64}", "");

    for (const auto &[rang, etudiant] : promotion.classement()) {
        std::println("{:>3}. {:<32} {:>6.2f} {}", rang, etudiant->nomComplet(),
                     uin::arrondir(etudiant->moyenne()), etudiant->mention());
    }

    std::println();
    std::println("Responsable pédagogique :{}", responsable.nomComplet());
    std::println("Grade : {}", responsable.grade());
}

void afficherAnnuaire(std::span<const uin::Personne *const> personnes) {
    std::println("\n{:=<64}", "");
    std::println("Annuaire ({} personnes)", personnes.size());
    std::println("{:=<64}", "");

    for (const uin::Personne *personne : personnes) {
        std::println("{:<26}{}", personne->statut(), personne->nomComplet());
    }
}

// -----------------------------------------------------------------------------
// Affichage de toutes les données
// -----------------------------------------------------------------------------

void afficherDonnees(const uin::DonneesUIN &donnees) {
    std::println("\nProgramme — {} ({} crédits)", donnees.semestre.libelle(),
                 donnees.semestre.totalCredits());

    for (const auto &ue : donnees.semestre.ues()) {
        std::println(" {:<8} {:<30} {:>2} cr. {}", ue->code(), ue->intitule(), ue->credits(),
                     ue->evaluation().description());
    }

    // Relevés.
    for (const uin::Etudiant &etudiant : donnees.promotion.etudiants()) {
        afficherReleve(etudiant, donnees.responsable, donnees.agent);
    }

    // Classement.
    afficherClassement(donnees.promotion, donnees.responsable);

    // Annuaire polymorphique.
    std::vector<const uin::Personne *> annuaire{&donnees.responsable, &donnees.agent};

    annuaire.reserve(2 + donnees.promotion.effectif());

    for (const uin::Etudiant &etudiant : donnees.promotion.etudiants()) {
        annuaire.push_back(&etudiant);
    }

    afficherAnnuaire(std::span<const uin::Personne *const>{annuaire});

    // Observation du partage des UE.
    std::println("\nPropriétaires des UE :");

    for (const auto &ue : donnees.semestre.ues()) {
        std::println(" UE {} : {} propriétaire(s)", ue->code(), ue.use_count());
    }
}

} // namespace

// =============================================================================
// PROGRAMME PRINCIPAL
// =============================================================================

int main(int argc, char *argv[]) {
    const std::span arguments{argv, static_cast<std::size_t>(argc)};

    Options options;

    switch (traiterOptions(arguments, options)) {
    case Suite::Terminer:
        return EXIT_SUCCESS;

    case Suite::Erreur:
        return EXIT_FAILURE;

    case Suite::Continuer:
        break;
    }

    try {
        uin::DonneesUIN donnees = [&]() {
            if (options.fichierDonnees) {
                std::error_code erreur;

                const bool existe = std::filesystem::exists(*options.fichierDonnees, erreur);

                if (erreur) {
                    throw uin::ErreurFichier("Impossible de verifier le fichier de donnees : " +
                                             erreur.message());
                }

                if (existe) {
                    std::println("Chargement des données depuis : {}",
                                 options.fichierDonnees->string());

                    return uin::charger(*options.fichierDonnees);
                }

                std::println("Le fichier {} n'existe pas. Saisie de nouvelles données.",
                             options.fichierDonnees->string());

                uin::DonneesUIN nouvellesDonnees = saisirDonnees();

                uin::sauvegarder(*options.fichierDonnees, nouvellesDonnees);

                std::println("\nDonnées sauvegardées dans : {}", options.fichierDonnees->string());

                return nouvellesDonnees;
            }

            return saisirDonnees();
        }();

        // Export CSV facultatif.
        if (options.fichierCsv) {
            uin::exporterNotesCsv(*options.fichierCsv, donnees);

            std::println("\nNotes exportées dans : {}", options.fichierCsv->string());
        }

        // Affichage des données chargées ou saisies.
        afficherDonnees(donnees);

    } catch (const uin::SaisieInterrompue &erreur) {
        std::println(stderr, "\n{}", erreur.what());
        return 2;

    } catch (const uin::ErreurUIN &erreur) {
        std::println(stderr, "Erreur métier : {}", erreur.what());
        return EXIT_FAILURE;

    } catch (const std::exception &erreur) {
        std::println(stderr, "Erreur inattendue : {}", erreur.what());
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
