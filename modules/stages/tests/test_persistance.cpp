// Tests d'intégration : sauvegarde, rechargement CSV et protection des fichiers.

#include "outils_test.hpp"

#include <filesystem>
#include <fstream>
#include <iterator>

using namespace uin::stages;
using namespace uin::stages::tests;
namespace fs = std::filesystem;

namespace {

const char *const fichiers[] = {
    "enseignants.csv", "etudiants.csv",   "salles.csv", "organismes.csv",  "tuteurs.csv",
    "offres.csv",      "conventions.csv", "stages.csv", "soutenances.csv", "integrite.hmac"};

// Dossier temporaire supprimé à la destruction.
class DossierTemporaire {
  public:
    explicit DossierTemporaire(const std::string &nom)
        : chemin_{fs::temp_directory_path() / ("uin_stages_" + nom)} {
        fs::remove_all(chemin_);
    }

    ~DossierTemporaire() {
        std::error_code ignore;
        fs::remove_all(chemin_, ignore);
    }

    DossierTemporaire(const DossierTemporaire &) = delete;
    DossierTemporaire &operator=(const DossierTemporaire &) = delete;

    [[nodiscard]] const fs::path &chemin() const noexcept {
        return chemin_;
    }

  private:
    fs::path chemin_;
};

std::string lire(const fs::path &chemin) {
    std::ifstream flux{chemin, std::ios::binary};
    return {std::istreambuf_iterator<char>{flux}, std::istreambuf_iterator<char>{}};
}

// Remplace un fichier (les fichiers exportés sont en lecture seule : on les supprime d'abord).
// Simule une modification manuelle : la signature n'est PAS recalculée.
void modifierAMain(const fs::path &chemin, const std::string &texte) {
    fs::remove(chemin);
    std::ofstream flux{chemin, std::ios::binary | std::ios::trunc};
    flux << texte;
}

// Fabrique un fichier incorrect mais correctement signé, pour tester la validation du format
// et des données (et non la protection d'intégrité).
void fabriquerSigne(const PersistanceCsv &csv, const fs::path &dossier, const std::string &nom,
                    const std::string &texte) {
    modifierAMain(dossier / nom, texte);
    csv.sceller(dossier);
}

bool ecritureInterdite(const fs::path &chemin) {
    const fs::perms p = fs::status(chemin).permissions();
    return (p & (fs::perms::owner_write | fs::perms::group_write | fs::perms::others_write)) ==
           fs::perms::none;
}

// Jeu complet : tous les fichiers contiennent au moins une ligne de données.
GestionStages jeuComplet() {
    GestionStages g = jeuDeBase();
    g.ajouterOrganisme(Organisme{"ORG-2", "Société \"Alpha\"; Beta", "Rue 1, Niamey", "Services"});
    g.ajouterOffre(OffreStage{"OFF-1", "ORG-2", "Stage développement", "Python; C++", 12});
    g.changerEtatStage("STG-1", EtatStage::ConventionSignee);
    g.changerEtatStage("STG-2", EtatStage::ConventionSignee);
    g.changerEtatStage("STG-2", EtatStage::EnCours);
    g.planifierSoutenance("SOUT-1", "STG-1", Date{"2025-07-10"}, Heure{"09:00"}, 45, "SAL-001",
                          "ENS-001", "ENS-004");
    return g;
}

void testEmpreintes(Verificateur &v) {
    v.groupe("Empreintes SHA-256 et HMAC (vecteurs officiels)");
    v.verifier(sha256Hex("abc") ==
                   "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad",
               "SHA-256 de « abc » (FIPS 180-4)");
    v.verifier(sha256Hex("") == "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855",
               "SHA-256 de la chaîne vide");
    v.verifier(hmacSha256Hex(std::string(20, '\x0b'), "Hi There") ==
                   "b0344c61d8db38535ca8afceaf0bf12b881dc200c9833da726e9376c2e32cff7",
               "HMAC-SHA256, cas de test 1 (RFC 4231)");
    v.verifier(hmacSha256Hex("Jefe", "what do ya want for nothing?") ==
                   "5bdcc146bf60754e6a042426089575c75a003f089d2739839dec58b964ec3843",
               "HMAC-SHA256, cas de test 2 (RFC 4231)");
}

void testAllerRetour(Verificateur &v) {
    v.groupe("Aller-retour CSV (un contrôle par fichier)");
    const DossierTemporaire d1{"aller"};
    const DossierTemporaire d2{"retour"};
    const PersistanceCsv csv;

    const GestionStages original = jeuComplet();
    csv.exporter(original, d1.chemin());

    GestionStages recharge;
    csv.importer(recharge, d1.chemin());
    csv.exporter(recharge, d2.chemin());

    // Si le rechargement est fidèle, la ré-exportation est identique octet pour octet
    // (y compris les signatures).
    for (const char *nom : fichiers) {
        v.verifier(fs::exists(d1.chemin() / nom) &&
                       lire(d1.chemin() / nom) == lire(d2.chemin() / nom),
                   std::string{"aller-retour identique : "} + nom);
    }

    v.verifier(recharge.organismes().size() == 2 && recharge.tuteurs().size() == 1 &&
                   recharge.offres().size() == 1 && recharge.conventions().size() == 2 &&
                   recharge.stages().size() == 2 && recharge.enseignants().size() == 6 &&
                   recharge.etudiants().size() == 3 &&
                   recharge.planificateur().salles().size() == 2 &&
                   recharge.planificateur().soutenances().size() == 1,
               "les effectifs sont conservés");
    v.verifier(recharge.chercherStage("STG-2")->etat() == EtatStage::EnCours,
               "l'état d'un stage est conservé");
    v.verifier(recharge.organismes().at("ORG-2").nom() == "Société \"Alpha\"; Beta",
               "guillemets et points-virgules dans un champ conservés");
    v.verifier(recharge.planificateur().soutenances().front().jury().president().codeEnseignant ==
                   "ENS-001",
               "le jury d'une soutenance est reconstitué");
    v.verifier(recharge.planificateur().soutenances().front().jury().id() == "JUR-001",
               "l'identifiant du jury est reconstitué");

    const std::string brut = lire(d1.chemin() / "organismes.csv");
    v.verifier(brut.starts_with("\xEF\xBB\xBF") &&
                   brut.find("id;nom;adresse;secteur") != std::string::npos,
               "fichier lisible dans un tableur : BOM UTF-8, séparateur « ; », en-têtes");
}

void testImportRemplace(Verificateur &v) {
    v.groupe("Import : remplacement du contenu");
    const DossierTemporaire d{"remplace"};
    const PersistanceCsv csv;
    csv.exporter(jeuComplet(), d.chemin());

    GestionStages cible = jeuDeBase();
    cible.ajouterOrganisme(Organisme{"ORG-TMP", "Provisoire", "", ""});
    csv.importer(cible, d.chemin());
    v.verifier(!cible.organismes().contains("ORG-TMP") && cible.organismes().contains("ORG-2"),
               "l'import remplace les données existantes");
}

void testProtection(Verificateur &v) {
    v.groupe("Protection des fichiers : lecture seule, signatures, écriture atomique");
    const DossierTemporaire d{"protection"};
    const PersistanceCsv csv;
    csv.exporter(jeuComplet(), d.chemin());

    bool tousProteges = true;
    for (const char *nom : fichiers) {
        tousProteges = tousProteges && ecritureInterdite(d.chemin() / nom);
    }
    v.verifier(tousProteges, "après l'export, les 10 fichiers sont en lecture seule");

    bool aucunTemporaire = true;
    for (const auto &entree : fs::directory_iterator{d.chemin()}) {
        aucunTemporaire = aucunTemporaire && entree.path().extension() != ".tmp";
    }
    v.verifier(aucunTemporaire, "aucun fichier temporaire ne subsiste après l'export");

    csv.exporter(jeuComplet(), d.chemin());
    GestionStages g;
    csv.importer(g, d.chemin());
    v.verifier(g.stages().size() == 2,
               "un nouvel export remplace sans problème les fichiers protégés");

    const std::string originalOrganismes = lire(d.chemin() / "organismes.csv");
    const std::string originalSignatures = lire(d.chemin() / "integrite.hmac");
    GestionStages cible = jeuDeBase();
    const std::size_t organismesAvant = cible.organismes().size();

    // 1. Modification d'une cellule à la main
    std::string modifie = originalOrganismes;
    modifie.replace(modifie.find("Niger Telecom"), 13, "Niger Telecon");
    modifierAMain(d.chemin() / "organismes.csv", modifie);
    v.verifierException<IntegriteFichier>([&] { csv.importer(cible, d.chemin()); },
                                          "une lettre modifiée à la main est détectée");

    // 2. Ligne ajoutée à la main
    modifierAMain(d.chemin() / "organismes.csv", originalOrganismes + "ORG-9;Faux;;\n");
    v.verifierException<IntegriteFichier>([&] { csv.importer(cible, d.chemin()); },
                                          "une ligne ajoutée à la main est détectée");

    // 3. Fichier tronqué
    modifierAMain(d.chemin() / "organismes.csv", originalOrganismes.substr(0, 20));
    v.verifierException<IntegriteFichier>([&] { csv.importer(cible, d.chemin()); },
                                          "un fichier tronqué est détecté");

    // 4. Échange de deux fichiers signés
    modifierAMain(d.chemin() / "organismes.csv", lire(d.chemin() / "salles.csv"));
    v.verifierException<IntegriteFichier>([&] { csv.importer(cible, d.chemin()); },
                                          "le remplacement par un autre fichier signé est détecté");
    modifierAMain(d.chemin() / "organismes.csv", originalOrganismes);

    // 5. Fichier de signatures altéré ou supprimé
    modifierAMain(d.chemin() / "integrite.hmac", "0000  organismes.csv\n");
    v.verifierException<IntegriteFichier>([&] { csv.importer(cible, d.chemin()); },
                                          "un fichier de signatures falsifié est détecté");
    fs::remove(d.chemin() / "integrite.hmac");
    v.verifierException<IntegriteFichier>([&] { csv.importer(cible, d.chemin()); },
                                          "des fichiers sans signature sont refusés");
    modifierAMain(d.chemin() / "integrite.hmac", originalSignatures);

    v.verifier(cible.organismes().size() == organismesAvant && cible.organismes().contains("ORG-1"),
               "après tous ces refus, la cible est intacte (garantie forte)");

    // Les fichiers remis dans leur état d'origine sont de nouveau acceptés.
    csv.importer(cible, d.chemin());
    v.verifier(cible.organismes().size() == 2, "les fichiers restaurés sont de nouveau acceptés");
}

void testErreurs(Verificateur &v) {
    v.groupe("Fichiers absents ou incorrects (fichiers correctement signés)");
    const DossierTemporaire d{"erreurs"};
    const PersistanceCsv csv;
    csv.exporter(jeuComplet(), d.chemin());

    GestionStages cible = jeuDeBase();
    const std::size_t organismesAvant = cible.organismes().size();

    v.verifierException<uin::ErreurFichier>(
        [&] { csv.importer(cible, d.chemin() / "dossier_inexistant"); }, "dossier absent signalé");

    const std::string organismes = lire(d.chemin() / "organismes.csv");

    fabriquerSigne(csv, d.chemin(), "organismes.csv", "id;nom;adresse\nORG-1;X;Y\n");
    v.verifierException<uin::FormatInvalide>([&] { csv.importer(cible, d.chemin()); },
                                             "en-têtes incorrects refusés");

    fabriquerSigne(csv, d.chemin(), "organismes.csv",
                   "id;nom;adresse;secteur\nORG-1;SeulementDeuxChamps\n");
    v.verifierException<uin::FormatInvalide>([&] { csv.importer(cible, d.chemin()); },
                                             "ligne avec trop peu de colonnes refusée");

    fabriquerSigne(csv, d.chemin(), "organismes.csv",
                   "id;nom;adresse;secteur\nORG-1;\"Pas fermé;A;B\n");
    v.verifierException<uin::FormatInvalide>([&] { csv.importer(cible, d.chemin()); },
                                             "guillemet non refermé refusé");
    fabriquerSigne(csv, d.chemin(), "organismes.csv", organismes);

    // Donnée incohérente : tuteur rattaché à un organisme inexistant
    const std::string tuteurs = lire(d.chemin() / "tuteurs.csv");
    fabriquerSigne(csv, d.chemin(), "tuteurs.csv",
                   "id;nom;prenom;fonction;id_organisme\nTUT-9;Nom;Prenom;Chef;ORG-FANTOME\n");
    try {
        csv.importer(cible, d.chemin());
        v.verifier(false, "référence inconnue refusée");
    } catch (const uin::FormatInvalide &e) {
        const std::string message = e.what();
        v.verifier(message.find("tuteurs.csv ligne 2") != std::string::npos,
                   "référence inconnue refusée, avec fichier et ligne dans le message : " +
                       message);
    }
    fabriquerSigne(csv, d.chemin(), "tuteurs.csv", tuteurs);

    const std::string offres = lire(d.chemin() / "offres.csv");
    fabriquerSigne(
        csv, d.chemin(), "offres.csv",
        "id;id_organisme;intitule;description;duree_semaines\nOFF-9;ORG-1;Stage;;douze\n");
    v.verifierException<uin::FormatInvalide>([&] { csv.importer(cible, d.chemin()); },
                                             "durée non numérique refusée");
    fabriquerSigne(csv, d.chemin(), "offres.csv", offres);

    const std::string conventions = lire(d.chemin() / "conventions.csv");
    fabriquerSigne(csv, d.chemin(), "conventions.csv",
                   "id;matricule;id_organisme;id_tuteur;code_encadrant;date_debut;date_fin;sujet\n"
                   "C-9;UIN-2024-001;ORG-1;TUT-1;ENS-002;2025-02-31;2025-06-01;Sujet\n");
    v.verifierException<uin::FormatInvalide>([&] { csv.importer(cible, d.chemin()); },
                                             "date impossible refusée");
    fabriquerSigne(csv, d.chemin(), "conventions.csv", conventions);

    const std::string salles = lire(d.chemin() / "salles.csv");
    fabriquerSigne(csv, d.chemin(), "salles.csv", "id;nom\nSAL-001;Amphi\nSAL-002;Amphi\n");
    v.verifierException<uin::FormatInvalide>([&] { csv.importer(cible, d.chemin()); },
                                             "deux salles de même nom refusées");
    fabriquerSigne(csv, d.chemin(), "salles.csv", salles);

    fs::remove(d.chemin() / "soutenances.csv");
    v.verifierException<uin::ErreurFichier>([&] { csv.importer(cible, d.chemin()); },
                                            "fichier soutenances.csv manquant signalé");

    v.verifier(cible.organismes().size() == organismesAvant && cible.organismes().contains("ORG-1"),
               "après tous ces échecs, la cible est intacte (garantie forte)");
}

void testDonneesDemo(Verificateur &v) {
    v.groupe("Fichiers de démonstration livrés (donnees/demo)");
    GestionStages g;
    PersistanceCsv{}.importer(g, UIN_STAGES_DONNEES_DEMO);
    v.verifier(g.stages().size() == 3 && g.conventions().size() == 3 &&
                   g.enseignants().size() == 6 && g.planificateur().soutenances().size() == 1,
               "le jeu de démonstration (signé) se recharge sans erreur");

    const DossierTemporaire d{"demo"};
    PersistanceCsv{}.exporter(g, d.chemin());
    bool identique = true;
    for (const char *nom : fichiers) {
        identique =
            identique && lire(d.chemin() / nom) == lire(fs::path{UIN_STAGES_DONNEES_DEMO} / nom);
    }
    v.verifier(identique,
               "le jeu de démonstration est stable (recharger puis exporter ne change rien)");
}

void testVide(Verificateur &v) {
    v.groupe("Données vides");
    const DossierTemporaire d{"vide"};
    const PersistanceCsv csv;
    csv.exporter(GestionStages{}, d.chemin());

    GestionStages cible = jeuDeBase();
    csv.importer(cible, d.chemin());
    v.verifier(cible.organismes().empty() && cible.stages().empty() &&
                   cible.planificateur().soutenances().empty(),
               "des fichiers sans enregistrement donnent un état vide");
}

} // namespace

int main() {
    Verificateur v;
    testEmpreintes(v);
    testAllerRetour(v);
    testImportRemplace(v);
    testProtection(v);
    testErreurs(v);
    testDonneesDemo(v);
    testVide(v);
    return v.bilan("test_stages_persistance");
}
