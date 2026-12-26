#include "uincampus/stages/services/persistance_csv.hpp"

#include "uincampus/erreurs.hpp"
#include "uincampus/stages/commun/date.hpp"
#include "uincampus/stages/commun/empreinte.hpp"
#include "uincampus/stages/commun/erreurs.hpp"

#include <algorithm>
#include <array>
#include <charconv>
#include <format>
#include <fstream>
#include <iterator>
#include <map>
#include <span>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

namespace uin::stages {

namespace {

using namespace std::string_view_literals;

constexpr char separateur = ';';
constexpr std::string_view bomUtf8 = "\xEF\xBB\xBF";

// Clé de signature interne (voir la limite documentée dans persistance_csv.hpp).
constexpr std::string_view cleIntegrite = "UIN-Campus/Stages/integrite/v1 : cle interne";

using Champs = std::vector<std::string>;
using Entetes = std::span<const std::string_view>;

struct Ligne {
    std::size_t numero;
    Champs champs;
};

struct TableCsv {
    std::string fichier;
    std::vector<Ligne> lignes;
};

// ------------------------------------------------------------------ écriture

std::string proteger(std::string_view champ) {
    // Les retours à la ligne sont remplacés : une ligne CSV = un enregistrement.
    std::string propre{champ};
    std::ranges::replace(propre, '\n', ' ');
    std::ranges::replace(propre, '\r', ' ');

    if (propre.find_first_of("\";") == std::string::npos) {
        return propre;
    }

    std::string resultat{"\""};
    for (const char c : propre) {
        if (c == '"') {
            resultat += '"';
        }
        resultat += c;
    }
    resultat += '"';
    return resultat;
}

// Fabrique le contenu complet d'un fichier CSV (BOM, en-têtes, lignes).
std::string construireContenu(Entetes entetes, const std::vector<Champs> &lignes) {
    std::string contenu{bomUtf8};
    const auto ajouterLigne = [&contenu](const Champs &champs) {
        for (std::size_t i{0}; i < champs.size(); ++i) {
            if (i > 0) {
                contenu += separateur;
            }
            contenu += proteger(champs[i]);
        }
        contenu += '\n';
    };

    ajouterLigne(Champs{entetes.begin(), entetes.end()});
    for (const Champs &ligne : lignes) {
        ajouterLigne(ligne);
    }
    return contenu;
}

// ------------------------------------------------------------------ lecture

std::string joindre(Entetes champs) {
    std::string resultat;
    for (const std::string_view champ : champs) {
        if (!resultat.empty()) {
            resultat += separateur;
        }
        resultat += champ;
    }
    return resultat;
}

Champs decouper(std::string_view ligne) {
    Champs champs;
    std::string courant;
    bool entreGuillemets = false;

    for (std::size_t i{0}; i < ligne.size(); ++i) {
        const char c = ligne[i];
        if (entreGuillemets) {
            if (c == '"' && i + 1 < ligne.size() && ligne[i + 1] == '"') {
                courant += '"';
                ++i;
            } else if (c == '"') {
                entreGuillemets = false;
            } else {
                courant += c;
            }
        } else if (c == '"') {
            entreGuillemets = true;
        } else if (c == separateur) {
            champs.push_back(std::move(courant));
            courant.clear();
        } else {
            courant += c;
        }
    }

    if (entreGuillemets) {
        throw uin::FormatInvalide{"guillemet non refermé"};
    }
    champs.push_back(std::move(courant));
    return champs;
}

TableCsv lireTable(std::string_view nom, const std::string &contenu, Entetes entetesAttendus) {
    std::istringstream flux{contenu};
    TableCsv table{std::string{nom}, {}};
    std::string texte;
    std::size_t numero{0};
    bool entetesLus = false;

    while (std::getline(flux, texte)) {
        ++numero;
        if (numero == 1 && texte.starts_with(bomUtf8)) {
            texte.erase(0, bomUtf8.size());
        }
        if (!texte.empty() && texte.back() == '\r') {
            texte.pop_back();
        }
        if (texte.find_first_not_of(" \t") == std::string::npos) {
            continue; // ligne vide
        }

        Champs champs;
        try {
            champs = decouper(texte);
        } catch (const uin::FormatInvalide &e) {
            throw uin::FormatInvalide{std::format("{} ligne {} : {}", nom, numero, e.what())};
        }

        if (!entetesLus) {
            if (!std::ranges::equal(champs, entetesAttendus)) {
                throw uin::FormatInvalide{std::format("{} : en-têtes inattendus (attendu : {})",
                                                      nom, joindre(entetesAttendus))};
            }
            entetesLus = true;
            continue;
        }

        if (champs.size() != entetesAttendus.size()) {
            throw uin::FormatInvalide{std::format("{} ligne {} : {} colonnes au lieu de {}", nom,
                                                  numero, champs.size(), entetesAttendus.size())};
        }
        table.lignes.push_back(Ligne{numero, std::move(champs)});
    }

    if (!entetesLus) {
        throw uin::FormatInvalide{std::format("{} : fichier vide (en-têtes manquants)", nom)};
    }
    return table;
}

// Applique `traiter` à chaque ligne et rattache toute erreur au fichier et au numéro de ligne.
template <typename F> void pourChaqueLigne(const TableCsv &table, F traiter) {
    for (const Ligne &ligne : table.lignes) {
        try {
            traiter(ligne.champs);
        } catch (const uin::ErreurUIN &e) {
            throw uin::FormatInvalide{
                std::format("{} ligne {} : {}", table.fichier, ligne.numero, e.what())};
        } catch (const std::invalid_argument &e) {
            throw uin::FormatInvalide{
                std::format("{} ligne {} : {}", table.fichier, ligne.numero, e.what())};
        }
    }
}

unsigned versEntier(const std::string &texte, std::string_view champ) {
    unsigned valeur{0};
    const char *fin = texte.data() + texte.size();
    const auto [ptr, ec] = std::from_chars(texte.data(), fin, valeur);
    if (texte.empty() || ec != std::errc{} || ptr != fin) {
        throw uin::FormatInvalide{std::format("{} : nombre invalide « {} »", champ, texte)};
    }
    return valeur;
}

uin::Grade versGrade(const std::string &texte) {
    for (const uin::Grade grade : {uin::Grade::Assistant, uin::Grade::MaitreAssistant,
                                   uin::Grade::MaitreDeConferences, uin::Grade::Professeur}) {
        if (uin::libelle(grade) == texte) {
            return grade;
        }
    }
    throw uin::FormatInvalide{std::format("grade inconnu « {} »", texte)};
}

EtatStage versEtat(const std::string &texte) {
    const auto etat = etatDepuisLibelle(texte);
    if (!etat) {
        throw uin::FormatInvalide{std::format("état de stage inconnu « {} »", texte)};
    }
    return *etat;
}

// ------------------------------------------------------------------ en-têtes

constexpr std::array entetesEnseignants{"code"sv, "nom"sv, "prenom"sv, "grade"sv, "specialite"sv};
constexpr std::array entetesEtudiants{"matricule"sv, "nom_complet"sv};
constexpr std::array entetesSalles{"id"sv, "nom"sv};
constexpr std::array entetesOrganismes{"id"sv, "nom"sv, "adresse"sv, "secteur"sv};
constexpr std::array entetesTuteurs{"id"sv, "nom"sv, "prenom"sv, "fonction"sv, "id_organisme"sv};
constexpr std::array entetesOffres{"id"sv, "id_organisme"sv, "intitule"sv, "description"sv,
                                   "duree_semaines"sv};
constexpr std::array entetesConventions{"id"sv,        "matricule"sv,      "id_organisme"sv,
                                        "id_tuteur"sv, "code_encadrant"sv, "date_debut"sv,
                                        "date_fin"sv,  "sujet"sv};
constexpr std::array entetesStages{"id"sv, "matricule"sv, "id_convention"sv, "intitule"sv,
                                   "etat"sv};
constexpr std::array entetesSoutenances{"id"sv,          "id_stage"sv,      "date"sv,
                                        "heure_debut"sv, "duree_minutes"sv, "id_salle"sv,
                                        "president"sv,   "rapporteur"sv,    "encadrant"sv};

constexpr std::string_view fichierEnseignants = "enseignants.csv";
constexpr std::string_view fichierEtudiants = "etudiants.csv";
constexpr std::string_view fichierSalles = "salles.csv";
constexpr std::string_view fichierOrganismes = "organismes.csv";
constexpr std::string_view fichierTuteurs = "tuteurs.csv";
constexpr std::string_view fichierOffres = "offres.csv";
constexpr std::string_view fichierConventions = "conventions.csv";
constexpr std::string_view fichierStages = "stages.csv";
constexpr std::string_view fichierSoutenances = "soutenances.csv";

constexpr std::array nomsFichiers{fichierEnseignants, fichierEtudiants, fichierSalles,
                                  fichierOrganismes,  fichierTuteurs,   fichierOffres,
                                  fichierConventions, fichierStages,    fichierSoutenances};

// ------------------------------------------------------------------ intégrité et fichiers

namespace fs = std::filesystem;

using Contenus = std::map<std::string, std::string, std::less<>>;

// Signature d'un fichier : le nom entre dans le message, pour qu'on ne puisse pas échanger
// deux fichiers signés entre eux.
std::string signer(std::string_view nom, const std::string &contenu) {
    return hmacSha256Hex(cleIntegrite, std::format("{}\n{}", nom, contenu));
}

std::string construireManifeste(const Contenus &contenus) {
    std::string manifeste =
        "# UIN-Campus Stages - signatures d'integrite\n"
        "# Ne pas modifier : toute modification manuelle des fichiers CSV est detectee et "
        "refusee au chargement.\n";
    for (const std::string_view nom : nomsFichiers) {
        manifeste += std::format("{}  {}\n", signer(nom, contenus.at(std::string{nom})), nom);
    }
    return manifeste;
}

std::string lireContenu(const fs::path &dossier, std::string_view nom) {
    const fs::path chemin = dossier / std::string{nom};
    std::ifstream flux{chemin, std::ios::binary};
    if (!flux) {
        throw uin::ErreurFichier{
            std::format("Fichier introuvable ou illisible : « {} »", chemin.string())};
    }
    return {std::istreambuf_iterator<char>{flux}, std::istreambuf_iterator<char>{}};
}

// Écrit tous les fichiers sous un nom temporaire, les passe en lecture seule, puis les renomme.
// Si l'écriture échoue en route, les fichiers existants ne sont pas touchés.
void ecrireAtomiquement(const fs::path &dossier, const Contenus &fichiers) {
    std::error_code erreur;
    fs::create_directories(dossier, erreur);
    if (erreur) {
        throw uin::ErreurFichier{std::format("Impossible de créer le dossier « {} » : {}",
                                             dossier.string(), erreur.message())};
    }

    std::vector<fs::path> temporaires;
    const auto nettoyer = [&temporaires] {
        for (const fs::path &temporaire : temporaires) {
            std::error_code ignore;
            fs::remove(temporaire, ignore);
        }
    };

    try {
        for (const auto &[nom, contenu] : fichiers) {
            const fs::path temporaire = dossier / (nom + ".tmp");
            temporaires.push_back(temporaire);

            {
                std::ofstream flux{temporaire, std::ios::binary | std::ios::trunc};
                flux << contenu;
                flux.flush();
                if (!flux) {
                    throw uin::ErreurFichier{
                        std::format("Impossible d'écrire le fichier « {} »", temporaire.string())};
                }
            }

            fs::permissions(temporaire,
                            fs::perms::owner_read | fs::perms::group_read | fs::perms::others_read,
                            fs::perm_options::replace, erreur);
            if (erreur) {
                throw uin::ErreurFichier{std::format("Impossible de protéger « {} » : {}",
                                                     temporaire.string(), erreur.message())};
            }
        }

        for (const auto &[nom, contenu] : fichiers) {
            fs::rename(dossier / (nom + ".tmp"), dossier / nom, erreur);
            if (erreur) {
                throw uin::ErreurFichier{
                    std::format("Impossible de remplacer « {} » : {}", nom, erreur.message())};
            }
        }
    } catch (...) {
        nettoyer();
        throw;
    }
}

std::map<std::string, std::string, std::less<>> lireManifeste(const std::string &texte) {
    std::map<std::string, std::string, std::less<>> signatures;
    std::istringstream flux{texte};
    std::string ligne;
    while (std::getline(flux, ligne)) {
        if (!ligne.empty() && ligne.back() == '\r') {
            ligne.pop_back();
        }
        if (ligne.empty() || ligne.front() == '#') {
            continue;
        }
        const std::size_t separation = ligne.find("  ");
        if (separation == std::string::npos) {
            throw IntegriteFichier{
                std::format("{} : ligne illisible", PersistanceCsv::nomFichierIntegrite)};
        }
        signatures[ligne.substr(separation + 2)] = ligne.substr(0, separation);
    }
    return signatures;
}

// Refuse le chargement si un fichier ne correspond plus à sa signature.
void verifierIntegrite(const Contenus &contenus, const std::string &manifeste) {
    const auto signatures = lireManifeste(manifeste);

    std::string alteres;
    for (const std::string_view nom : nomsFichiers) {
        const auto it = signatures.find(nom);
        if (it == signatures.end() || it->second != signer(nom, contenus.at(std::string{nom}))) {
            alteres += alteres.empty() ? "" : ", ";
            alteres += nom;
        }
    }

    if (!alteres.empty()) {
        throw IntegriteFichier{
            std::format("Fichier(s) modifié(s) en dehors de l'application ou corrompu(s) : {}. "
                        "Chargement refusé : "
                        "les données ne peuvent être modifiées que depuis l'application.",
                        alteres)};
    }
}

} // namespace

// ---------------------------------------------------------------------- export

void PersistanceCsv::exporter(const GestionStages &source, const fs::path &dossier) const {
    Contenus contenus;
    std::vector<Champs> lignes;

    const auto ajouter = [&](std::string_view nom, Entetes entetes) {
        contenus[std::string{nom}] = construireContenu(entetes, lignes);
        lignes.clear();
    };

    for (const auto &[code, e] : source.enseignants()) {
        lignes.push_back(
            {code, e.nom(), e.prenom(), std::string{uin::libelle(e.grade())}, e.specialite()});
    }
    ajouter(fichierEnseignants, entetesEnseignants);

    for (const auto &[matricule, nom] : source.etudiants()) {
        lignes.push_back({matricule.texte(), nom});
    }
    ajouter(fichierEtudiants, entetesEtudiants);

    for (const auto &[id, salle] : source.planificateur().salles()) {
        lignes.push_back({id, salle.nom()});
    }
    ajouter(fichierSalles, entetesSalles);

    for (const auto &[id, o] : source.organismes()) {
        lignes.push_back({id, o.nom(), o.adresse(), o.secteurActivite()});
    }
    ajouter(fichierOrganismes, entetesOrganismes);

    for (const auto &[id, t] : source.tuteurs()) {
        lignes.push_back({id, t.nom(), t.prenom(), t.fonction(), t.idOrganisme()});
    }
    ajouter(fichierTuteurs, entetesTuteurs);

    for (const auto &[id, o] : source.offres()) {
        lignes.push_back({id, o.idOrganisme(), o.intitule(), o.description(),
                          std::to_string(o.dureeSemaines())});
    }
    ajouter(fichierOffres, entetesOffres);

    for (const auto &[id, c] : source.conventions()) {
        lignes.push_back({id, c.matriculeEtudiant().texte(), c.idOrganisme(), c.idTuteur(),
                          c.codeEncadrant(), c.dateDebut().texte(), c.dateFin().texte(),
                          c.sujet()});
    }
    ajouter(fichierConventions, entetesConventions);

    for (const auto &[id, s] : source.stages()) {
        lignes.push_back({id, s.matriculeEtudiant().texte(), s.idConvention(), s.intitule(),
                          std::string{libelle(s.etat())}});
    }
    ajouter(fichierStages, entetesStages);

    for (const Soutenance &s : source.planificateur().soutenances()) {
        lignes.push_back({s.id(), s.idStage(), s.date().texte(), s.heureDebut().texte(),
                          std::to_string(s.dureeMinutes()), s.idSalle(),
                          s.jury().president().codeEnseignant, s.jury().rapporteur().codeEnseignant,
                          s.jury().encadrant().codeEnseignant});
    }
    ajouter(fichierSoutenances, entetesSoutenances);

    contenus[std::string{nomFichierIntegrite}] = construireManifeste(contenus);
    ecrireAtomiquement(dossier, contenus);
}

void PersistanceCsv::sceller(const fs::path &dossier) const {
    Contenus contenus;
    for (const std::string_view nom : nomsFichiers) {
        contenus[std::string{nom}] = lireContenu(dossier, nom);
    }

    Contenus manifeste;
    manifeste[std::string{nomFichierIntegrite}] = construireManifeste(contenus);
    ecrireAtomiquement(dossier, manifeste);
}

// ---------------------------------------------------------------------- import

void PersistanceCsv::importer(GestionStages &cible, const fs::path &dossier) const {
    if (!fs::is_directory(dossier)) {
        throw uin::ErreurFichier{std::format("Dossier introuvable : « {} »", dossier.string())};
    }

    // 1. Intégrité : aucun octet n'est interprété avant d'avoir vérifié les signatures.
    if (!fs::exists(dossier / std::string{nomFichierIntegrite})) {
        throw IntegriteFichier{std::format(
            "Fichier de signatures « {} » absent : ces fichiers n'ont pas été produits par "
            "l'application (ou la signature a été supprimée). Chargement refusé.",
            nomFichierIntegrite)};
    }

    Contenus contenus;
    for (const std::string_view nom : nomsFichiers) {
        contenus[std::string{nom}] = lireContenu(dossier, nom);
    }
    verifierIntegrite(contenus, lireContenu(dossier, nomFichierIntegrite));

    // 2. Lecture de la structure de chaque fichier.
    const auto table = [&contenus](std::string_view nom, Entetes entetes) {
        return lireTable(nom, contenus.at(std::string{nom}), entetes);
    };
    const TableCsv enseignants = table(fichierEnseignants, entetesEnseignants);
    const TableCsv etudiants = table(fichierEtudiants, entetesEtudiants);
    const TableCsv salles = table(fichierSalles, entetesSalles);
    const TableCsv organismes = table(fichierOrganismes, entetesOrganismes);
    const TableCsv tuteurs = table(fichierTuteurs, entetesTuteurs);
    const TableCsv offres = table(fichierOffres, entetesOffres);
    const TableCsv conventions = table(fichierConventions, entetesConventions);
    const TableCsv stages = table(fichierStages, entetesStages);
    const TableCsv soutenances = table(fichierSoutenances, entetesSoutenances);

    // 3. Construction dans un service neuf, avec toutes les validations métier.
    GestionStages nouveau{cible.gradeMinimalPresident()};

    pourChaqueLigne(enseignants, [&](const Champs &c) {
        nouveau.enregistrerEnseignant(
            c[0], uin::Enseignant{uin::EtatCivil{c[1], c[2]}, versGrade(c[3]), c[4]});
    });

    pourChaqueLigne(etudiants, [&](const Champs &c) {
        nouveau.enregistrerEtudiant(uin::Matricule{c[0]}, c[1]);
    });

    pourChaqueLigne(salles, [&](const Champs &c) { nouveau.ajouterSalle(Salle{c[0], c[1]}); });

    pourChaqueLigne(organismes, [&](const Champs &c) {
        nouveau.ajouterOrganisme(Organisme{c[0], c[1], c[2], c[3]});
    });

    pourChaqueLigne(tuteurs, [&](const Champs &c) {
        nouveau.ajouterTuteur(Tuteur{c[0], c[1], c[2], c[3], c[4]});
    });

    pourChaqueLigne(offres, [&](const Champs &c) {
        nouveau.ajouterOffre(
            OffreStage{c[0], c[1], c[2], c[3], versEntier(c[4], "duree_semaines")});
    });

    pourChaqueLigne(conventions, [&](const Champs &c) {
        nouveau.ajouterConvention(ConventionStage{c[0], uin::Matricule{c[1]}, c[2], c[3], c[4],
                                                  Date{c[5]}, Date{c[6]}, c[7]});
    });

    pourChaqueLigne(stages, [&](const Champs &c) {
        nouveau.ajouterStage(Stage{c[0], uin::Matricule{c[1]}, c[2], c[3], versEtat(c[4])});
    });

    pourChaqueLigne(soutenances, [&](const Champs &c) {
        const Jury jury = nouveau.composerJury(c[1], c[6], c[7]);
        if (jury.encadrant().codeEnseignant != c[8]) {
            throw uin::FormatInvalide{std::format(
                "l'encadrant « {} » ne correspond pas à celui de la convention (« {} »)", c[8],
                jury.encadrant().codeEnseignant)};
        }
        nouveau.planifierSoutenance(c[0], c[1], Date{c[2]}, Heure{c[3]},
                                    versEntier(c[4], "duree_minutes"), c[5], c[6], c[7]);
    });

    cible = std::move(nouveau);
}

} // namespace uin::stages
