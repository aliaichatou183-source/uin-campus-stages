#include "uincampus/persistence.hpp"

#include "uincampus/erreurs.hpp"
#include "uincampus/evaluation.hpp"

#include <nlohmann/json.hpp>

#include <algorithm>
#include <chrono>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <map>
#include <sstream>
#include <string>
#include <system_error>
#include <utility>

namespace uin {
namespace {

using json = nlohmann::json;

// -----------------------------------------------------------------------------
// Date et heure UTC
// -----------------------------------------------------------------------------

std::string horodatageUtc() {
    const auto maintenant = std::chrono::system_clock::now();
    const std::time_t temps = std::chrono::system_clock::to_time_t(maintenant);

    const std::tm *utc = std::gmtime(&temps);

    if (utc == nullptr) {
        return "date-indisponible";
    }

    std::ostringstream flux;
    flux << std::put_time(utc, "%Y-%m-%dT%H:%M:%SZ");
    return flux.str();
}

// -----------------------------------------------------------------------------
// Conversion du mode d'évaluation
// -----------------------------------------------------------------------------

json serialiserEvaluation(const ModeEvaluation &mode) {
    const ParametresEvaluation parametres = mode.parametres();

    return {{"type", static_cast<int>(parametres.type)},
            {"poidsControleContinu", parametres.poidsControleContinu},
            {"nombreDevoirs", parametres.nombreDevoirs}};
}

std::shared_ptr<const ModeEvaluation> deserialiserEvaluation(const json &donnees) {
    ParametresEvaluation parametres;

    const int type = donnees.at("type").get<int>();

    if (type < static_cast<int>(TypeEvaluation::ExamenSeul) ||
        type > static_cast<int>(TypeEvaluation::MoyenneDesDevoirs)) {
        throw FormatInvalide("Type d'evaluation inconnu.");
    }

    parametres.type = static_cast<TypeEvaluation>(type);
    parametres.poidsControleContinu = donnees.at("poidsControleContinu").get<double>();
    parametres.nombreDevoirs = donnees.at("nombreDevoirs").get<int>();

    return creerModeEvaluation(parametres);
}

// -----------------------------------------------------------------------------
// Conversion des UE
// -----------------------------------------------------------------------------

json serialiserUE(const UE &ue) {
    return {{"code", ue.code()},
            {"intitule", ue.intitule()},
            {"credits", ue.credits()},
            {"coefficient", ue.coefficient()},
            {"evaluation", serialiserEvaluation(ue.evaluation())}};
}

UE deserialiserUE(const json &donnees) {
    auto evaluation = deserialiserEvaluation(donnees.at("evaluation"));

    return UE(donnees.at("code").get<std::string>(), donnees.at("intitule").get<std::string>(),
              donnees.at("credits").get<int>(), donnees.at("coefficient").get<double>(),
              std::move(evaluation));
}

// -----------------------------------------------------------------------------
// Conversion des enseignants
// -----------------------------------------------------------------------------

json serialiserEnseignant(const Enseignant &enseignant) {
    json ues = json::array();

    for (const auto &code : enseignant.uesAssurees()) {
        ues.push_back(code);
    }

    return {{"nom", enseignant.nom()},
            {"prenom", enseignant.prenom()},
            {"grade", static_cast<int>(enseignant.grade())},
            {"specialite", enseignant.specialite()},
            {"uesAssurees", std::move(ues)}};
}

Enseignant deserialiserEnseignant(const json &donnees) {
    const int grade = donnees.at("grade").get<int>();

    if (grade < static_cast<int>(Grade::Assistant) || grade > static_cast<int>(Grade::Professeur)) {
        throw FormatInvalide("Grade d'enseignant inconnu.");
    }

    Enseignant enseignant(
        EtatCivil{donnees.at("nom").get<std::string>(), donnees.at("prenom").get<std::string>()},
        static_cast<Grade>(grade), donnees.at("specialite").get<std::string>());

    for (const auto &code : donnees.at("uesAssurees").get<std::vector<std::string>>()) {
        enseignant.attribuerUE(code);
    }

    return enseignant;
}

// -----------------------------------------------------------------------------
// Conversion des agents administratifs
// -----------------------------------------------------------------------------

json serialiserAdministratif(const Administratif &agent) {
    return {{"nom", agent.nom()},
            {"prenom", agent.prenom()},
            {"service", agent.service()},
            {"fonction", agent.fonction()}};
}

Administratif deserialiserAdministratif(const json &donnees) {
    return Administratif(
        EtatCivil{donnees.at("nom").get<std::string>(), donnees.at("prenom").get<std::string>()},
        donnees.at("service").get<std::string>(), donnees.at("fonction").get<std::string>());
}

// -----------------------------------------------------------------------------
// Conversion des étudiants et de leurs résultats
// -----------------------------------------------------------------------------

json serialiserEtudiant(const Etudiant &etudiant) {
    json resultats = json::array();

    for (const auto &resultat : etudiant.resultats()) {
        resultats.push_back({{"codeUE", resultat.ue->code()}, {"note", resultat.note.valeur()}});
    }

    return {{"matricule", etudiant.matricule().texte()},
            {"nom", etudiant.nom()},
            {"prenom", etudiant.prenom()},
            {"resultats", std::move(resultats)}};
}

Etudiant deserialiserEtudiant(const json &donnees,
                              const std::map<std::string, std::shared_ptr<const UE>> &ues) {
    Etudiant etudiant(Identite{Matricule(donnees.at("matricule").get<std::string>()),
                               donnees.at("nom").get<std::string>(),
                               donnees.at("prenom").get<std::string>()});

    for (const auto &resultat : donnees.at("resultats")) {
        const std::string code = resultat.at("codeUE").get<std::string>();

        const auto position = ues.find(code);

        if (position == ues.end()) {
            throw FormatInvalide("Un resultat fait reference a une UE inexistante : " + code);
        }

        etudiant.enregistrerResultat(position->second, Note(resultat.at("note").get<double>()));
    }

    return etudiant;
}

// -----------------------------------------------------------------------------
// Conversion d'une promotion
// -----------------------------------------------------------------------------

json serialiserPromotion(const Promotion &promotion) {
    json etudiants = json::array();

    for (const auto &etudiant : promotion.etudiants()) {
        etudiants.push_back(serialiserEtudiant(etudiant));
    }

    return {{"nom", promotion.nom()}, {"etudiants", std::move(etudiants)}};
}

// -----------------------------------------------------------------------------
// Conversion de toutes les données
// -----------------------------------------------------------------------------

json serialiserDonnees(const DonneesUIN &donnees) {
    json ues = json::array();

    for (const auto &ue : donnees.semestre.ues()) {
        ues.push_back(serialiserUE(*ue));
    }

    return {{"version", versionFormat},
            {"horodatage_utc", horodatageUtc()},

            {"semestre", {{"libelle", donnees.semestre.libelle()}, {"ues", std::move(ues)}}},

            {"promotion", serialiserPromotion(donnees.promotion)},

            {"responsable", serialiserEnseignant(donnees.responsable)},

            {"agent", serialiserAdministratif(donnees.agent)},

            {"generateur",
             {{"annee", donnees.generateur.annee()},
              {"dernierNumero", donnees.generateur.dernierNumero()}}}};
}

// -----------------------------------------------------------------------------
// Échappement des champs CSV
// -----------------------------------------------------------------------------

std::string champCsv(const std::string &valeur) {
    const bool guillemetsNecessaires =
        valeur.find(';') != std::string::npos || valeur.find('"') != std::string::npos ||
        valeur.find('\n') != std::string::npos || valeur.find('\r') != std::string::npos;

    if (!guillemetsNecessaires) {
        return valeur;
    }

    std::string resultat = "\"";

    for (const char caractere : valeur) {
        if (caractere == '"') {
            resultat += "\"\"";
        } else {
            resultat += caractere;
        }
    }

    resultat += '"';
    return resultat;
}

std::string nombreCsv(double valeur) {
    std::ostringstream flux;
    flux << std::fixed << std::setprecision(2) << valeur;

    std::string resultat = flux.str();
    std::replace(resultat.begin(), resultat.end(), '.', ',');

    return resultat;
}

} // namespace

// =============================================================================
// SAUVEGARDE JSON
// =============================================================================

void sauvegarder(const std::filesystem::path &chemin, const DonneesUIN &donnees) {
    if (chemin.empty()) {
        throw ErreurFichier("Chemin de sauvegarde vide.");
    }

    const std::filesystem::path temporaire = chemin.string() + ".tmp";

    try {
        const json document = serialiserDonnees(donnees);

        {
            std::ofstream fichier(temporaire, std::ios::binary | std::ios::trunc);

            if (!fichier) {
                throw ErreurFichier("Impossible de creer le fichier temporaire.");
            }

            fichier << document.dump(4) << '\n';
            fichier.flush();

            if (!fichier) {
                throw ErreurFichier("Erreur pendant l'ecriture du fichier JSON.");
            }
        }

        std::error_code erreur;
        std::filesystem::rename(temporaire, chemin, erreur);

        if (erreur) {
            throw ErreurFichier("Impossible de remplacer le fichier de destination : " +
                                erreur.message());
        }
    } catch (const ErreurFichier &) {
        std::error_code ignore;
        std::filesystem::remove(temporaire, ignore);
        throw;
    } catch (const std::exception &erreur) {
        std::error_code ignore;
        std::filesystem::remove(temporaire, ignore);

        throw ErreurFichier("Echec de la sauvegarde JSON : " + std::string(erreur.what()));
    }
}

// =============================================================================
// CHARGEMENT JSON
// =============================================================================

DonneesUIN charger(const std::filesystem::path &chemin) {
    if (chemin.empty()) {
        throw ErreurFichier("Chemin de chargement vide.");
    }

    std::ifstream fichier(chemin, std::ios::binary);

    if (!fichier) {
        throw ErreurFichier("Impossible d'ouvrir le fichier : " + chemin.string());
    }

    try {
        json document;
        fichier >> document;

        if (!document.is_object()) {
            throw FormatInvalide("Le document JSON doit contenir un objet.");
        }

        const int version = document.at("version").get<int>();

        if (version != versionFormat) {
            throw FormatInvalide("Version de fichier non prise en charge.");
        }

        // Reconstruction du semestre et des UE.
        const auto &donneesSemestre = document.at("semestre");

        Semestre semestre(donneesSemestre.at("libelle").get<std::string>());

        std::map<std::string, std::shared_ptr<const UE>> ues;

        for (const auto &donneesUE : donneesSemestre.at("ues")) {
            auto ue = semestre.ajouterUE(deserialiserUE(donneesUE));
            ues.emplace(ue->code(), std::move(ue));
        }

        // Reconstruction de la promotion.
        const auto &donneesPromotion = document.at("promotion");

        Promotion promotion(donneesPromotion.at("nom").get<std::string>());

        for (const auto &donneesEtudiant : donneesPromotion.at("etudiants")) {
            promotion.inscrire(deserialiserEtudiant(donneesEtudiant, ues));
        }

        Enseignant responsable = deserialiserEnseignant(document.at("responsable"));

        Administratif agent = deserialiserAdministratif(document.at("agent"));

        const auto &donneesGenerateur = document.at("generateur");

        Matricule::Generateur generateur(donneesGenerateur.at("annee").get<int>(),
                                         donneesGenerateur.at("dernierNumero").get<int>());

        return DonneesUIN{std::move(semestre), std::move(promotion), std::move(responsable),
                          std::move(agent), std::move(generateur)};
    } catch (const FormatInvalide &) {
        throw;
    } catch (const std::exception &erreur) {
        throw FormatInvalide("Fichier JSON invalide ou donnees incoherentes : " +
                             std::string(erreur.what()));
    }
}

// =============================================================================
// EXPORT CSV
// =============================================================================

void exporterNotesCsv(const std::filesystem::path &chemin, const DonneesUIN &donnees) {
    if (chemin.empty()) {
        throw ErreurFichier("Chemin d'export CSV vide.");
    }

    std::ofstream fichier(chemin, std::ios::binary | std::ios::trunc);

    if (!fichier) {
        throw ErreurFichier("Impossible de creer le fichier CSV : " + chemin.string());
    }

    // BOM UTF-8 pour faciliter l'ouverture dans les tableurs.
    fichier.write("\xEF\xBB\xBF", 3);

    fichier << "Matricule;Nom;Prenom;Code UE;Intitule UE;"
            << "Credits;Coefficient;Note\n";

    for (const auto &etudiant : donnees.promotion.etudiants()) {
        for (const auto &resultat : etudiant.resultats()) {
            fichier << champCsv(etudiant.matricule().texte()) << ';' << champCsv(etudiant.nom())
                    << ';' << champCsv(etudiant.prenom()) << ';' << champCsv(resultat.ue->code())
                    << ';' << champCsv(resultat.ue->intitule()) << ';' << resultat.ue->credits()
                    << ';' << nombreCsv(resultat.ue->coefficient()) << ';'
                    << nombreCsv(resultat.note.valeur()) << '\n';
        }
    }

    fichier.flush();

    if (!fichier) {
        throw ErreurFichier("Erreur pendant l'ecriture du fichier CSV.");
    }
}

} // namespace uin
