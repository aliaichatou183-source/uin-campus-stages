// Application console du module Stages et soutenances.
// Couche « application » : elle lit les saisies, appelle GestionStages / PersistanceCsv et
// affiche les résultats. Aucune règle métier ici : les refus viennent des services.

#include "demo.hpp"

#include "uincampus/stages/stages.hpp"

#include <algorithm>
#include <charconv>
#include <chrono>
#include <filesystem>
#include <format>
#include <iostream>
#include <limits>
#include <print>
#include <string>
#include <string_view>
#include <vector>

using namespace uin::stages;

namespace {

// ------------------------------------------------------------------ saisie

std::string demander(std::string_view question) {
    std::print("{} : ", question);
    std::string reponse;
    if (!std::getline(std::cin, reponse)) {
        throw uin::SaisieInterrompue{};
    }
    // retire les espaces de début et de fin
    const auto debut = reponse.find_first_not_of(" \t\r");
    if (debut == std::string::npos) {
        return {};
    }
    const auto fin = reponse.find_last_not_of(" \t\r");
    return reponse.substr(debut, fin - debut + 1);
}

unsigned demanderNombre(std::string_view question) {
    const std::string texte = demander(question);
    unsigned valeur{0};
    const char *fin = texte.data() + texte.size();
    const auto [ptr, ec] = std::from_chars(texte.data(), fin, valeur);
    if (texte.empty() || ec != std::errc{} || ptr != fin) {
        throw DonneeInvalide{std::format("« {} » n'est pas un nombre positif", texte)};
    }
    return valeur;
}

uin::Grade demanderGrade() {
    std::println("  1. Assistant  2. Maître-assistant  3. Maître de conférences  4. Professeur");
    switch (demanderNombre("Grade (1-4)")) {
    case 1:
        return uin::Grade::Assistant;
    case 2:
        return uin::Grade::MaitreAssistant;
    case 3:
        return uin::Grade::MaitreDeConferences;
    case 4:
        return uin::Grade::Professeur;
    default:
        throw DonneeInvalide{"Grade inconnu"};
    }
}

// ------------------------------------------------------------------ choix dans une liste

// Un élément proposé à l'utilisateur : `valeur` est son identifiant (jamais saisi au clavier),
// `libelle` ce qui s'affiche.
struct Option {
    std::string valeur;
    std::string libelle;
};

// Affiche une liste numérotée et renvoie l'identifiant de l'élément choisi.
std::string choisirParmi(std::string_view titre, const std::vector<Option> &options) {
    if (options.empty()) {
        throw DonneeInvalide{
            std::format("Aucun élément disponible pour « {} » : créez-en un d'abord", titre)};
    }

    std::println("{} :", titre);
    for (std::size_t i{0}; i < options.size(); ++i) {
        std::println("  {}. {}", i + 1, options[i].libelle);
    }

    const unsigned choix = demanderNombre("Votre choix (numéro)");
    if (choix < 1 || choix > options.size()) {
        throw DonneeInvalide{"Numéro hors de la liste"};
    }
    return options[choix - 1].valeur;
}

std::vector<Option> optionsOrganismes(const GestionStages &g) {
    std::vector<Option> options;
    for (const auto &[id, o] : g.organismes()) {
        options.push_back({id, std::format("{} — {}", id, o.nom())});
    }
    return options;
}

std::vector<Option> optionsTuteurs(const GestionStages &g, const Identifiant &idOrganisme) {
    std::vector<Option> options;
    for (const auto &[id, t] : g.tuteurs()) {
        if (t.idOrganisme() == idOrganisme) {
            options.push_back({id, std::format("{} — {} ({})", id, t.nomComplet(), t.fonction())});
        }
    }
    return options;
}

std::vector<Option> optionsEnseignants(const GestionStages &g) {
    std::vector<Option> options;
    for (const auto &[code, e] : g.enseignants()) {
        options.push_back(
            {code, std::format("{} — {} ({})", code, e.nomComplet(), uin::libelle(e.grade()))});
    }
    return options;
}

// Étudiants qui n'ont pas encore de convention.
std::vector<Option> optionsEtudiantsSansConvention(const GestionStages &g) {
    std::vector<Option> options;
    for (const auto &[matricule, nom] : g.etudiants()) {
        const bool conventionne = std::ranges::any_of(g.conventions(), [&](const auto &paire) {
            return paire.second.matriculeEtudiant() == matricule;
        });
        if (!conventionne) {
            options.push_back({matricule.texte(), std::format("{} — {}", matricule.texte(), nom)});
        }
    }
    return options;
}

// Conventions qui n'ont pas encore de stage.
std::vector<Option> optionsConventionsSansStage(const GestionStages &g) {
    std::vector<Option> options;
    for (const auto &[id, c] : g.conventions()) {
        const bool aUnStage = std::ranges::any_of(
            g.stages(), [&](const auto &paire) { return paire.second.idConvention() == id; });
        if (!aUnStage) {
            options.push_back({id, std::format("{} — étudiant {} — {}", id,
                                               c.matriculeEtudiant().texte(), c.sujet())});
        }
    }
    return options;
}

std::vector<Option> optionsStages(const GestionStages &g) {
    std::vector<Option> options;
    for (const auto &[id, s] : g.stages()) {
        options.push_back({id, std::format("{} — {} — {} ({})", id, s.matriculeEtudiant().texte(),
                                           s.intitule(), libelle(s.etat()))});
    }
    return options;
}

std::vector<Option> optionsSalles(const GestionStages &g) {
    std::vector<Option> options;
    for (const auto &[id, salle] : g.planificateur().salles()) {
        options.push_back({id, std::format("{} — {}", id, salle.nom())});
    }
    return options;
}

std::vector<Option> optionsSallesLibres(const std::vector<Salle> &salles) {
    std::vector<Option> options;
    for (const Salle &salle : salles) {
        options.push_back({salle.id(), std::format("{} — {}", salle.id(), salle.nom())});
    }
    return options;
}

std::string nomSalle(const GestionStages &g, const Identifiant &idSalle) {
    const auto it = g.planificateur().salles().find(idSalle);
    return it == g.planificateur().salles().end() ? idSalle : it->second.nom();
}

std::vector<Option> optionsSoutenances(const GestionStages &g) {
    std::vector<Option> options;
    for (const Soutenance &s : g.planificateur().soutenances()) {
        options.push_back({s.id(), std::format("{} — stage {} — {} {} — {}", s.id(), s.idStage(),
                                               s.date().texte(), s.heureDebut().texte(),
                                               nomSalle(g, s.idSalle()))});
    }
    return options;
}

int anneeCourante() {
    using namespace std::chrono;
    return static_cast<int>(year_month_day{floor<days>(system_clock::now())}.year());
}

// ------------------------------------------------------------------ affichage

void listerOrganismes(const GestionStages &g) {
    std::println("--- Organismes ({}) ---", g.organismes().size());
    for (const auto &[id, o] : g.organismes()) {
        std::println("{} | {} | {} | {}", id, o.nom(), o.adresse(), o.secteurActivite());
    }
}

void listerTuteurs(const GestionStages &g) {
    std::println("--- Tuteurs ({}) ---", g.tuteurs().size());
    for (const auto &[id, t] : g.tuteurs()) {
        std::println("{} | {} | {} | organisme {}", id, t.nomComplet(), t.fonction(),
                     t.idOrganisme());
    }
}

void listerOffres(const GestionStages &g) {
    std::println("--- Offres ({}) ---", g.offres().size());
    for (const auto &[id, o] : g.offres()) {
        std::println("{} | {} | organisme {} | {} semaines", id, o.intitule(), o.idOrganisme(),
                     o.dureeSemaines());
    }
}

void listerConventions(const GestionStages &g) {
    std::println("--- Conventions ({}) ---", g.conventions().size());
    for (const auto &[id, c] : g.conventions()) {
        std::println("{} | étudiant {} | organisme {} | tuteur {} | encadrant {} | {} -> {} | {}",
                     id, c.matriculeEtudiant().texte(), c.idOrganisme(), c.idTuteur(),
                     c.codeEncadrant(), c.dateDebut().texte(), c.dateFin().texte(), c.sujet());
    }
}

void listerStages(const GestionStages &g) {
    std::println("--- Stages ({}) ---", g.stages().size());
    for (const auto &[id, s] : g.stages()) {
        std::println("{} | étudiant {} | convention {} | {} | état : {}", id,
                     s.matriculeEtudiant().texte(), s.idConvention(), s.intitule(),
                     libelle(s.etat()));
    }
}

void afficherSoutenance(const GestionStages &g, const Soutenance &s) {
    std::println("{} | stage {} | {} {} -> {} | {} | jury {} : président {}, rapporteur {}, "
                 "encadrant {}",
                 s.id(), s.idStage(), s.date().texte(), s.heureDebut().texte(),
                 s.heureFin().texte(), nomSalle(g, s.idSalle()), s.jury().id(),
                 s.jury().president().codeEnseignant, s.jury().rapporteur().codeEnseignant,
                 s.jury().encadrant().codeEnseignant);
}

void listerSoutenances(const GestionStages &g) {
    std::println("--- Soutenances ({}) ---", g.planificateur().soutenances().size());
    for (const Soutenance &s : g.planificateur().soutenances()) {
        afficherSoutenance(g, s);
    }
}

void listerSalles(const GestionStages &g) {
    std::println("--- Salles enregistrées ({}) ---", g.planificateur().salles().size());
    for (const auto &[id, salle] : g.planificateur().salles()) {
        const auto occupations = g.planificateur().agendaSalle(id).size();
        std::println("{} | {} | {} soutenance(s) planifiée(s)", id, salle.nom(), occupations);
    }
}

void listerEnseignants(const GestionStages &g) {
    std::println("--- Enseignants ({}) ---", g.enseignants().size());
    for (const auto &[code, e] : g.enseignants()) {
        std::println("{} | {} | {} | {}", code, e.nomComplet(), uin::libelle(e.grade()),
                     e.specialite());
    }
}

void listerEtudiants(const GestionStages &g) {
    std::println("--- Étudiants ({}) ---", g.etudiants().size());
    for (const auto &[matricule, nom] : g.etudiants()) {
        std::println("{} | {}", matricule.texte(), nom);
    }
}

// ------------------------------------------------------------------ actions

void ajouterOrganisme(GestionStages &g) {
    std::string nom = demander("Nom");
    std::string adresse = demander("Adresse");
    std::string secteur = demander("Secteur d'activité");
    const Identifiant id = g.creerOrganisme(std::move(nom), std::move(adresse), std::move(secteur));
    std::println("Organisme créé : {}", id);
}

void ajouterTuteur(GestionStages &g) {
    const Identifiant organisme = choisirParmi("Organisme du tuteur", optionsOrganismes(g));
    std::string nom = demander("Nom");
    std::string prenom = demander("Prénom");
    std::string fonction = demander("Fonction");
    const Identifiant id =
        g.creerTuteur(std::move(nom), std::move(prenom), std::move(fonction), organisme);
    std::println("Tuteur créé : {}", id);
}

void ajouterOffre(GestionStages &g) {
    const Identifiant organisme = choisirParmi("Organisme de l'offre", optionsOrganismes(g));
    std::string intitule = demander("Intitulé");
    std::string description = demander("Description");
    const unsigned duree = demanderNombre("Durée en semaines");
    const Identifiant id =
        g.creerOffre(organisme, std::move(intitule), std::move(description), duree);
    std::println("Offre créée : {}", id);
}

void ajouterConvention(GestionStages &g) {
    const std::string matricule =
        choisirParmi("Étudiant (sans convention)", optionsEtudiantsSansConvention(g));
    const Identifiant organisme = choisirParmi("Organisme d'accueil", optionsOrganismes(g));
    const Identifiant tuteur = choisirParmi("Tuteur de l'organisme", optionsTuteurs(g, organisme));
    const CodeEnseignant encadrant = choisirParmi("Encadrant universitaire", optionsEnseignants(g));
    const std::string debut = demander("Date de début (AAAA-MM-JJ)");
    const std::string fin = demander("Date de fin (AAAA-MM-JJ)");
    std::string sujet = demander("Sujet");
    const Identifiant id = g.creerConvention(uin::Matricule{matricule}, organisme, tuteur,
                                             encadrant, Date{debut}, Date{fin}, std::move(sujet));
    std::println("Convention créée : {}", id);
}

void creerStage(GestionStages &g) {
    const Identifiant convention =
        choisirParmi("Convention (sans stage)", optionsConventionsSansStage(g));
    const Identifiant id = g.creerStage(convention);
    std::println("Stage créé : {} (état « Proposé »)", id);
}

void changerEtat(GestionStages &g) {
    const Identifiant idStage = choisirParmi("Stage", optionsStages(g));
    std::println("  1. Proposé  2. Convention signée  3. En cours  4. Rapport déposé  5. Soutenu  "
                 "6. Validé");
    const unsigned choix = demanderNombre("Nouvel état (1-6)");
    constexpr EtatStage etats[] = {EtatStage::Propose, EtatStage::ConventionSignee,
                                   EtatStage::EnCours, EtatStage::RapportDepose,
                                   EtatStage::Soutenu, EtatStage::Valide};
    if (choix < 1 || choix > std::size(etats)) {
        throw DonneeInvalide{"Choix d'état hors limites"};
    }
    g.changerEtatStage(idStage, etats[choix - 1]);
    std::println("Stage « {} » : nouvel état « {} ».", idStage, libelle(etats[choix - 1]));
}

void declarerSalle(GestionStages &g) {
    const Identifiant id = g.declarerSalle(demander("Nom de la salle (ex. Amphi 1)"));
    std::println("Salle déclarée : {}", id);
}

void sallesLibres(const GestionStages &g) {
    const std::string date = demander("Date (AAAA-MM-JJ)");
    const std::string heure = demander("Heure de début (HH:MM)");
    const unsigned duree = demanderNombre("Durée en minutes");
    const auto libres = g.planificateur().sallesDisponibles(Date{date}, Heure{heure}, duree);
    std::println("--- Salles libres le {} à {} pendant {} min ({} sur {}) ---", date, heure, duree,
                 libres.size(), g.planificateur().salles().size());
    for (const Salle &salle : libres) {
        std::println("{} | {}", salle.id(), salle.nom());
    }
}

void planifierSoutenance(GestionStages &g) {
    const Identifiant idStage = choisirParmi("Stage à soutenir", optionsStages(g));
    const std::string date = demander("Date (AAAA-MM-JJ)");
    const std::string heure = demander("Heure de début (HH:MM)");
    const unsigned duree = demanderNombre("Durée en minutes");

    const auto libres = g.planificateur().sallesDisponibles(Date{date}, Heure{heure}, duree);
    const Identifiant salle =
        choisirParmi("Salle libre sur ce créneau", optionsSallesLibres(libres));
    const CodeEnseignant president = choisirParmi("Président du jury", optionsEnseignants(g));
    const CodeEnseignant rapporteur = choisirParmi("Rapporteur", optionsEnseignants(g));

    const Identifiant id =
        g.creerSoutenance(idStage, Date{date}, Heure{heure}, duree, salle, president, rapporteur);
    std::println("Soutenance planifiée : {} (jury {})", id,
                 g.planificateur().chercher(id)->jury().id());
}

void annulerSoutenance(GestionStages &g) {
    const Identifiant id = choisirParmi("Soutenance à annuler", optionsSoutenances(g));
    g.annulerSoutenance(id);
    std::println("Soutenance {} annulée.", id);
}

void testerJury(const GestionStages &g) {
    const Identifiant idStage = choisirParmi("Stage", optionsStages(g));
    const CodeEnseignant president = choisirParmi("Président", optionsEnseignants(g));
    const CodeEnseignant rapporteur = choisirParmi("Rapporteur", optionsEnseignants(g));
    const Jury jury = g.composerJury(idStage, president, rapporteur);
    std::println("Jury valide ({}) : président {}, rapporteur {}, encadrant {}.", jury.id(),
                 jury.president().codeEnseignant, jury.rapporteur().codeEnseignant,
                 jury.encadrant().codeEnseignant);
}

void agendaSalle(const GestionStages &g) {
    const Identifiant idSalle = choisirParmi("Salle", optionsSalles(g));
    const auto agenda = g.planificateur().agendaSalle(idSalle);
    std::println("--- Agenda de {} ({} soutenance(s)) ---", nomSalle(g, idSalle), agenda.size());
    for (const Soutenance &s : agenda) {
        afficherSoutenance(g, s);
    }
}

void agendaMembre(const GestionStages &g) {
    const CodeEnseignant code = choisirParmi("Enseignant", optionsEnseignants(g));
    const auto agenda = g.planificateur().agendaMembre(code);
    std::println("--- Agenda de {} ({} soutenance(s)) ---", code, agenda.size());
    for (const Soutenance &s : agenda) {
        afficherSoutenance(g, s);
    }
}

void enregistrerEnseignant(GestionStages &g) {
    std::string nom = demander("Nom");
    std::string prenom = demander("Prénom");
    const uin::Grade grade = demanderGrade();
    std::string specialite = demander("Spécialité");
    const CodeEnseignant code = g.creerEnseignant(uin::Enseignant{
        uin::EtatCivil{std::move(nom), std::move(prenom)}, grade, std::move(specialite)});
    std::println("Enseignant enregistré : {}", code);
}

void enregistrerEtudiant(GestionStages &g) {
    std::string nom = demander("Nom complet");
    const auto matricule = g.creerEtudiant(std::move(nom), anneeCourante());
    std::println("Étudiant enregistré : {}", matricule.texte());
}

std::filesystem::path demanderDossier(const std::filesystem::path &parDefaut) {
    const std::string saisie = demander(std::format("Dossier [{}]", parDefaut.string()));
    return saisie.empty() ? parDefaut : std::filesystem::path{saisie};
}

void sauvegarder(const GestionStages &g, const std::filesystem::path &parDefaut) {
    const auto dossier = demanderDossier(parDefaut);
    PersistanceCsv{}.exporter(g, dossier);
    std::println("Données enregistrées dans « {} ».", dossier.string());
    std::println("Les fichiers sont signés et en lecture seule : ne les modifiez pas à la main "
                 "(ils seraient refusés au chargement). Ouvrez-les dans un tableur pour les "
                 "consulter seulement.");
}

void charger(GestionStages &g, const std::filesystem::path &parDefaut) {
    const auto dossier = demanderDossier(parDefaut);
    PersistanceCsv{}.importer(g, dossier);
    std::println("Données chargées depuis « {} ».", dossier.string());
}

void chargerDemo(GestionStages &g) {
    GestionStages vierge{g.gradeMinimalPresident()};
    app::remplirDemonstration(vierge);
    g = std::move(vierge);
    std::println("Jeu de démonstration chargé en mémoire (remplace les données actuelles).");
}

// ------------------------------------------------------------------ menus

// Exécute une action ; les erreurs métier sont affichées sans arrêter le programme.
template <typename F> void executer(F action) {
    try {
        action();
    } catch (const uin::SaisieInterrompue &) {
        throw; // fin de l'entrée : on remonte jusqu'à main
    } catch (const uin::ErreurUIN &e) {
        std::println("Erreur : {}", e.what());
    } catch (const std::invalid_argument &e) {
        std::println("Erreur : {}", e.what());
    }
}

// Affiche un sous-menu et renvoie le choix (0 = retour).
unsigned choisir(std::string_view titre, std::initializer_list<std::string_view> options,
                 std::string_view libelleZero = "Retour") {
    std::println("\n=== {} ===", titre);
    unsigned numero{1};
    for (const std::string_view option : options) {
        std::println("{}. {}", numero++, option);
    }
    std::println("0. {}", libelleZero);
    try {
        return demanderNombre("Votre choix");
    } catch (const DonneeInvalide &) {
        return std::numeric_limits<unsigned>::max(); // choix invalide
    }
}

void menuOrganismes(GestionStages &g) {
    for (;;) {
        const unsigned choix =
            choisir("Organismes, tuteurs et offres",
                    {"Lister les organismes", "Ajouter un organisme", "Lister les tuteurs",
                     "Ajouter un tuteur", "Lister les offres", "Ajouter une offre"});
        if (choix == 0) {
            return;
        }
        executer([&] {
            switch (choix) {
            case 1:
                listerOrganismes(g);
                break;
            case 2:
                ajouterOrganisme(g);
                break;
            case 3:
                listerTuteurs(g);
                break;
            case 4:
                ajouterTuteur(g);
                break;
            case 5:
                listerOffres(g);
                break;
            case 6:
                ajouterOffre(g);
                break;
            default:
                std::println("Choix invalide.");
            }
        });
    }
}

void menuStages(GestionStages &g) {
    for (;;) {
        const unsigned choix = choisir("Conventions et suivi des stages",
                                       {"Lister les conventions", "Établir une convention",
                                        "Créer le stage d'une convention", "Lister les stages",
                                        "Changer l'état d'un stage"});
        if (choix == 0) {
            return;
        }
        executer([&] {
            switch (choix) {
            case 1:
                listerConventions(g);
                break;
            case 2:
                ajouterConvention(g);
                break;
            case 3:
                creerStage(g);
                break;
            case 4:
                listerStages(g);
                break;
            case 5:
                changerEtat(g);
                break;
            default:
                std::println("Choix invalide.");
            }
        });
    }
}

void menuSoutenances(GestionStages &g) {
    for (;;) {
        const unsigned choix = choisir(
            "Jurys et soutenances",
            {"Lister les soutenances", "Déclarer une salle", "Lister les salles enregistrées",
             "Salles libres sur un créneau", "Planifier une soutenance", "Annuler une soutenance",
             "Tester la composition d'un jury", "Agenda d'une salle", "Agenda d'un enseignant"});
        if (choix == 0) {
            return;
        }
        executer([&] {
            switch (choix) {
            case 1:
                listerSoutenances(g);
                break;
            case 2:
                declarerSalle(g);
                break;
            case 3:
                listerSalles(g);
                break;
            case 4:
                sallesLibres(g);
                break;
            case 5:
                planifierSoutenance(g);
                break;
            case 6:
                annulerSoutenance(g);
                break;
            case 7:
                testerJury(g);
                break;
            case 8:
                agendaSalle(g);
                break;
            case 9:
                agendaMembre(g);
                break;
            default:
                std::println("Choix invalide.");
            }
        });
    }
}

void menuReferentiel(GestionStages &g) {
    for (;;) {
        const unsigned choix = choisir("Référentiel (enseignants et étudiants du noyau)",
                                       {"Lister les enseignants", "Enregistrer un enseignant",
                                        "Lister les étudiants", "Enregistrer un étudiant"});
        if (choix == 0) {
            return;
        }
        executer([&] {
            switch (choix) {
            case 1:
                listerEnseignants(g);
                break;
            case 2:
                enregistrerEnseignant(g);
                break;
            case 3:
                listerEtudiants(g);
                break;
            case 4:
                enregistrerEtudiant(g);
                break;
            default:
                std::println("Choix invalide.");
            }
        });
    }
}

void menuDonnees(GestionStages &g, const std::filesystem::path &dossier) {
    for (;;) {
        const unsigned choix =
            choisir("Données", {"Sauvegarder en CSV", "Charger depuis des fichiers CSV",
                                "Charger le jeu de démonstration"});
        if (choix == 0) {
            return;
        }
        executer([&] {
            switch (choix) {
            case 1:
                sauvegarder(g, dossier);
                break;
            case 2:
                charger(g, dossier);
                break;
            case 3:
                chargerDemo(g);
                break;
            default:
                std::println("Choix invalide.");
            }
        });
    }
}

} // namespace

int main(int argc, char *argv[]) {
    const std::filesystem::path dossier = argc > 1 ? argv[1] : "donnees/local";
    GestionStages gestion;

    std::println("UIN-Campus — Stages et soutenances");
    try {
        for (;;) {
            const unsigned choix =
                choisir("Menu principal",
                        {"Organismes, tuteurs et offres", "Conventions et suivi des stages",
                         "Jurys et soutenances", "Référentiel (enseignants, étudiants)",
                         "Données (sauvegarde, chargement, démonstration)"},
                        "Quitter");
            switch (choix) {
            case 0:
                std::println("Au revoir.");
                return 0;
            case 1:
                menuOrganismes(gestion);
                break;
            case 2:
                menuStages(gestion);
                break;
            case 3:
                menuSoutenances(gestion);
                break;
            case 4:
                menuReferentiel(gestion);
                break;
            case 5:
                menuDonnees(gestion, dossier);
                break;
            default:
                std::println("Choix invalide.");
            }
        }
    } catch (const uin::SaisieInterrompue &) {
        std::println("\nFin de l'entrée : arrêt du programme.");
        return 0;
    } catch (const std::exception &e) {
        std::println(stderr, "Erreur inattendue : {}", e.what());
        return 1;
    }
}
