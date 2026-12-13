# Rapport d'audit du squelette

Squelette audité : `uin-campus-stages-squelette.zip` (74 fichiers : noyau UIN-Campus + module `modules/stages/`).

## Limites de l'audit

- **Le cahier des charges officiel (PDF) n'était pas dans l'archive** : il n'a pas pu être consulté.
  Les règles ont été déduites de l'énoncé de la mission ; les points à confirmer sont listés
  dans `docs/conception.md` (§ Décisions à confirmer).
- Vérifications réellement exécutées : configuration CMake, compilation complète (noyau + module) avec
  GCC 14.2, tests CTest, tests sous AddressSanitizer + UBSan, `clang-tidy` (statistiques ci-dessous),
  scénario manuel de l'application console.
- **Non exécuté** : compilation avec Clang ou MSVC, essai sous Parrot OS, ouverture réelle des CSV
  dans Excel/LibreOffice (format conçu pour, non vérifié visuellement), publication GitHub.

## Constat sur le noyau

Le noyau n'a **pas été modifié**. Il compile et il est réutilisé (`Personne`, `Enseignant`, `Grade`,
`Etudiant`, `Matricule`, `Promotion`, `ErreurUIN`, `ConflitDonnees`, `FormatInvalide`, `ErreurFichier`,
`SaisieInterrompue`).

Point d'attention : le noyau utilise `<print>` : **GCC 14 minimum** (GCC 13 échoue, constaté).
Le noyau ne donne pas d'identifiant aux `Enseignant` : le module introduit un `CodeEnseignant`.

## Problèmes détectés dans le squelette et corrections

| # | Problème | Correction |
|---|---|---|
| 1 | Les 11 fichiers `.cpp` du module ne contenaient qu'un `TODO` : toutes les méthodes déclarées étaient sans définition (erreur d'édition de liens à la première utilisation) | Toutes implémentées |
| 2 | `ErreurStage` dérivait de `std::runtime_error`, pas de `uin::ErreurUIN` : deux hiérarchies d'erreurs | `ErreurStage : uin::ErreurUIN` ; ajout de `DonneeInvalide`, `EntiteIntrouvable` ; doublons = `uin::ConflitDonnees` du noyau |
| 3 | Étudiants identifiés par `std::string` alors que le noyau fournit `uin::Matricule` (validé) | `MatriculeEtudiant = uin::Matricule` |
| 4 | Dates et heures sous forme de `std::string` (« validation à implémenter ») | Types métier `Date` et `Heure` (validés, comparables, `operator<=>`, `==`, `<<`) |
| 5 | `Tuteur` dupliquait nom/prénom sans lien avec le noyau | `Tuteur` hérite de `uin::Personne` (classe abstraite du noyau, destructeur virtuel) |
| 6 | `Jury::membres()` retournait `const std::vector<…>` par valeur (qualificatif sans effet) ; `jury.hpp` utilisait `std::string_view` sans l'inclure | Corrigé |
| 7 | Aucun invariant appliqué (champs vides, durée nulle, fin avant début, rôles, grade du président, conflit d'intérêts) | Appliqués dans les constructeurs |
| 8 | `Stage` : impossible de reconstituer un stage déjà avancé (rechargement) | 2ᵉ constructeur avec état |
| 9 | `EtatStage` : seulement `transitionAutorisee` | Ajout `etatSuivant`, `etatDepuisLibelle`, `operator<<` ; transitions strictement linéaires |
| 10 | `GestionStages` : `ajouter*` sans contrôle, vecteurs sans recherche, aucune coordination (jury, soutenance, conventions) | Tables par identifiant, références vérifiées, unicité, composition du jury, planification |
| 11 | `PersistanceCsv::exporter/importer` sans accès aux données | Signatures `exporter(source, dossier)` / `importer(cible, dossier)`, 9 fichiers, garantie forte |
| 12 | `PlanificateurSoutenances` : `planifier` sans règles ; pas de gestion des salles | Salles déclarées, détection des conflits de salle et de jury, agendas |
| 13 | CMake : tests = `TODO`, `enable_testing()` absent de la racine (`ctest` inutilisable à la racine) | `enable_testing()` racine, 4 exécutables de test, définition `UIN_STAGES_DONNEES_DEMO` |
| 14 | CMake : pas d'alias `uin::stages`, pas de presets de test | Alias ajouté, `testPresets` ajoutés |
| 15 | `main.cpp` : menu factice | Menu complet relié aux services |
| 16 | `.gitignore` sans `*.tmp` | Ajouté |
| 17 | `README` annonçait `./build/debug/modules/stages/uin-stages` sans l'avoir vérifié | Chemin vérifié |

Options de compilation conservées intactes (`-Wall -Wextra -Wpedantic -Wshadow -Wconversion`) : **0 avertissement
du compilateur** sur le noyau et sur le module.

## clang-tidy (configuration du dépôt, module uniquement)

Aucune erreur. Restent des remarques de style `readability-*` non corrigées volontairement (noms courts comme
`it`, `id`, `c` ; indices de colonnes CSV) et quelques remarques `performance-*` /
`bugprone-easily-swappable-parameters` jugées sans conséquence ici (dont un faux positif sur le gabarit `inserer`).

## Révision 2 : corrections demandées après essai du programme

| # | Demande | Correction |
|---|---|---|
| R1 | L'utilisateur saisissait les identifiants à la main | Génération automatique et unique dans `GestionStages` (méthodes `creer…`) ; le menu ne demande plus aucun identifiant à la création et fait choisir les éléments existants dans des listes numérotées. Salles et jurys ont désormais un identifiant (`SAL-001`, `JUR-001`), enseignants (`ENS-001`) et étudiants (`UIN-AAAA-NNN`, générateur du noyau) aussi |
| R2 | Impossible de lister les salles | Nouvelle classe `Salle` ; menu « Lister les salles enregistrées » et « Salles libres sur un créneau » |
| R3 | CSV modifiables directement | Signatures HMAC-SHA256 vérifiées à l'import, fichiers en lecture seule, écriture atomique (voir `docs/conception.md` § 3 ter) |

Conséquences à connaître :
- Les fichiers CSV produits par la version précédente (sans `integrite.hmac`, colonne `salle` au lieu de `id_salle`) **ne se rechargent plus** : refaire une sauvegarde depuis l'application.
- `declarerSalle` renvoie maintenant l'identifiant ; `Soutenance::salle()` est devenu `idSalle()` ; `Jury` reçoit un identifiant à la construction.
- Contrôles exécutés : compilation GCC 14 debug (sanitizers) et release, 5 exécutables de test, tests de mutation (identifiants, signature, lecture seule, salles libres), SHA-256/HMAC vérifiés contre `hashlib` de Python et les vecteurs RFC 4231.
- Non vérifié : comportement des permissions sous un compte non administrateur (les tests tournent ici en `root`, ils contrôlent les bits de permission et non un refus d'écriture réel).
