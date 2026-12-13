# Répartition des tâches (3 membres, un seul module `modules/stages/`)

Tout le monde travaille dans le même module. Chaque membre est **propriétaire** de ses fichiers : il est
seul à les modifier ; pour toucher le fichier d'un autre, on lui demande (ou on passe par une Pull Request
qu'il relit).

| Membre | Compte GitHub | Rôle |
|---|---|---|
| 1 | `aliaichatou183-source` | Organismes et conventions |
| 2 | `chamsisi` | Suivi des stages et jurys |
| 3 | `Fatchima20` | Soutenances et planification |

## Membre 1 — Organismes et conventions
- **Fichiers** : `include|src/…/organismes/{organisme,offre_stage,tuteur,convention_stage}`, `tests/test_organismes.cpp`, `commun/date.*`
- **Classes** : `Organisme`, `OffreStage`, `Tuteur` (hérite de `uin::Personne`), `ConventionStage`, `Date`
- **Reste à faire / améliorer** : modification et suppression d'organismes/offres ; offres fermées ; règles de dates (stage dans l'année universitaire ?) ; `operator<<` sur `Organisme`.
- **Dépend de** : `commun/types.hpp`, `commun/validation.hpp`, noyau (`Personne`, `Matricule`).
- **Communique avec** : Membre 2 (une convention donne naissance à un `Stage`), Intégration (règles de `ajouterConvention`).

## Membre 2 — Suivi des stages et jurys
- **Fichiers** : `include|src/…/suivi/{etat_stage,stage,jury}`, `tests/test_suivi.cpp`
- **Classes** : `EtatStage`, `Stage`, `Jury`, `MembreJury`, `RoleJury`
- **Reste à faire / améliorer** : confirmer le grade minimal du président ; règles de conflit d'intérêts plus fines (ex. rapporteur ayant déjà encadré l'étudiant) ; éventuelle annulation d'un stage (nouvel état à valider avec l'enseignant).
- **Dépend de** : `commun/*`, noyau (`Grade`).
- **Communique avec** : Membre 3 (un `Jury` est porté par une `Soutenance`), Membre 1 (convention → encadrant).

## Membre 3 — Soutenances et planification
- **Fichiers** : `include|src/…/soutenances/{salle,soutenance,planificateur_soutenances}`, `tests/test_soutenances.cpp`
- **Classes** : `Salle`, `Soutenance`, `PlanificateurSoutenances` (registre des salles, liste, salles libres), `Heure` (dans `commun/date.*`, à partager avec le Membre 1)
- **Reste à faire / améliorer** : proposer un prochain créneau libre ; horaires d'ouverture des salles ; déplacer une soutenance.
- **Dépend de** : `Jury` (Membre 2), `commun/*`.
- **Communique avec** : Membre 2 (composition du jury), Intégration (`planifierSoutenance`).

## Responsabilités transversales (tournantes)
| Domaine | Fichiers | Qui |
|---|---|---|
| Intégration | `services/gestion_stages.*` (méthodes `creer…`), `services/persistance_csv.*` (signatures), `commun/identifiants.*`, `commun/empreinte.*`, `app/*`, CMake | Membre 1 (suggestion) ; toute modification annoncée aux deux autres |
| Tests d'intégration | `tests/test_persistance.cpp`, `tests/test_identifiants.cpp`, `tests/outils_test.hpp` | Membre 2 (suggestion) |
| Documentation | `README.md`, `docs/*`, `JOURNAL.md` | Membre 3 (suggestion) ; chacun tient le journal de ses séances |
| Git | branches, relectures, fusions | Tous : voir ci-dessous |

## Règle d'or sur les identifiants et les CSV
- Ne **jamais** inventer d'identifiant dans le code applicatif : passer par les méthodes `creer…`.
- Ne **jamais** modifier un CSV à la main (il serait refusé). Pour changer des données : utiliser l'application, puis « Sauvegarder ».

## Règles Git
1. `main` est toujours compilable et ses tests passent.
2. Une branche par membre : `membre1/organismes`, `membre2/suivi-jurys`, `membre3/soutenances`.
3. Avant de fusionner : `cmake --build --preset debug && ctest --preset debug`.
4. Un commit = une idée ; message à l'impératif (« Ajouter la détection de conflit de salle »).
5. Les fichiers de service (`gestion_stages.*`, `persistance_csv.*`) et les CMake : prévenir les autres avant de les modifier.

## Contrat entre les classes (ne pas changer sans accord)
`ConventionStage` → fournit `matriculeEtudiant()`, `codeEncadrant()` · `Stage` → `idConvention()`, `etat()` ·
`Jury` → `membres()`, `contient(code)` · `Soutenance` → `jury()`, `chevauche()`.
