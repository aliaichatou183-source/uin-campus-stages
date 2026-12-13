#pragma once

#include "uincampus/stages/services/gestion_stages.hpp"

#include <filesystem>
#include <string_view>

namespace uin::stages {

// [Intégration] Sauvegarde et rechargement des données du module au format CSV.
//
// Un dossier contient un fichier par type d'objet (enseignants.csv, etudiants.csv, salles.csv,
// organismes.csv, tuteurs.csv, offres.csv, conventions.csv, stages.csv, soutenances.csv) plus
// un fichier de signatures `integrite.hmac`. Format : UTF-8 avec BOM, séparateur « ; », première
// ligne = en-têtes, champs entre guillemets si nécessaire : les fichiers s'ouvrent dans un tableur.
//
// Protection des données (les modifications doivent passer par l'application) :
//  - chaque fichier est signé par un HMAC-SHA256 ; l'import refuse tout fichier dont le contenu
//    ne correspond plus à sa signature (modifié à la main, tronqué, remplacé, supprimé) ;
//  - à l'export, les fichiers sont écrits puis passés en lecture seule ;
//  - l'écriture est « tout ou rien » : fichiers temporaires puis renommage.
// Limite : la clé de signature est dans le code source de l'application. Cela protège contre les
// modifications accidentelles ou manuelles, pas contre une personne qui lirait le code et
// recalculerait les signatures.
//
// Cette classe ne contient aucune règle métier : elle passe par l'interface de GestionStages,
// donc les données rechargées sont validées comme des saisies.
class PersistanceCsv {
  public:
    static constexpr std::string_view nomFichierIntegrite = "integrite.hmac";

    /// Écrit tous les fichiers dans `dossier` (créé si nécessaire), les signe et les passe en
    /// lecture seule.
    /// @throws uin::ErreurFichier si le dossier ou un fichier n'est pas accessible en écriture.
    void exporter(const GestionStages &source, const std::filesystem::path &dossier) const;

    /// Remplace le contenu de `cible` par celui des fichiers de `dossier`.
    /// Garantie forte : `cible` n'est modifiée que si tout le chargement réussit.
    /// @throws uin::ErreurFichier si le dossier ou un fichier est absent ou illisible.
    /// @throws IntegriteFichier si un fichier a été modifié hors de l'application ou n'est pas
    /// signé.
    /// @throws uin::FormatInvalide si un fichier est mal formé ou contient des données
    ///         incohérentes (le message indique le fichier et la ligne).
    void importer(GestionStages &cible, const std::filesystem::path &dossier) const;

    /// Recalcule les signatures des fichiers présents dans `dossier`.
    /// Réservé aux outils internes et aux tests (fabriquer des fichiers volontairement
    /// incohérents mais signés) : l'application ne l'expose à aucun menu.
    void sceller(const std::filesystem::path &dossier) const;
};

} // namespace uin::stages
