# Dossier de conception — Stages et soutenances

## 1. Périmètre

STG-01 à STG-05 : organismes/offres/tuteurs, conventions, suivi des états d'un stage, jurys,
planification des soutenances sans conflit. Fonctionnalités avancées : non réalisées.

## 2. Architecture en couches

`app/main.cpp → services → domaine → noyau UIN-Campus`

- **Noyau** (réutilisé, non modifié) : `Matricule`, `Enseignant`, `Grade`, `Personne`, `Etudiant`, `Promotion`, `ErreurUIN`.
- **Domaine** : classes de valeur validées à la construction (aucune dépendance console/CSV).
- **Services** : `GestionStages` (règles entre objets), `PersistanceCsv` (fichiers).
- **Application** : menu console ; aucune règle métier.

## 3. Classes

| Classe | Rôle | Invariants principaux |
|---|---|---|
| `Date`, `Heure` | dates `AAAA-MM-JJ`, heures `HH:MM` | date réelle (1900–2100) ; `operator<=>`, `==`, `<<` |
| `Organisme` | structure d'accueil | id et nom non vides |
| `OffreStage` | offre d'un organisme | durée > 0 |
| `Tuteur` | professionnel de l'organisme ; **hérite de `uin::Personne`** (classe abstraite du noyau, destructeur virtuel) | identité, fonction, organisme renseignés |
| `ConventionStage` | étudiant + organisme + tuteur + encadrant, dates, sujet | fin > début |
| `EtatStage` | 6 états linéaires | un seul successeur par état |
| `Stage` | suivi d'un stage | transitions contrôlées (garantie forte) |
| `Jury` / `MembreJury` | identifiant généré (JUR-001), président, rapporteur, encadrant | rôles corrects, 3 personnes distinctes, grade du président ≥ minimum |
| `Salle` | salle de soutenance : identifiant généré (SAL-001) + nom | id et nom non vides ; nom unique |
| `Soutenance` | créneau, salle (par identifiant), jury | durée 1–480 min, fin avant minuit |
| `PlanificateurSoutenances` | registre des salles + agenda | pas de salle ni de membre en double au même moment, salle déclarée, 1 soutenance par stage ; liste des salles et salles libres sur un créneau |
| `GestionStages` | données + règles inter-objets | références valides, 1 convention par étudiant, 1 stage par convention |
| `PersistanceCsv` | 9 fichiers CSV + `integrite.hmac` | signatures HMAC-SHA256, lecture seule, écriture atomique ; import = remplacement atomique, erreurs avec fichier et ligne |
| `identifiants.hpp`, `empreinte.hpp` | génération des identifiants ; SHA-256/HMAC | `prochainIdentifiant` = plus grand numéro existant + 1 ; hachage vérifié par les vecteurs officiels |

Relations par identifiant (pas de pointeurs) : une convention référence `Matricule`, organisme, tuteur et code
enseignant ; le service vérifie l'existence. Les objets sont stockés par valeur dans des `std::map` (pas de
`new`/`delete`, pas de pointeur propriétaire).

## 3 bis. Identifiants générés automatiquement

L'utilisateur ne saisit **aucun identifiant** à la création : les méthodes `creer…` de `GestionStages`
(`creerOrganisme`, `creerTuteur`, `creerOffre`, `creerConvention`, `creerStage`, `creerSoutenance`,
`declarerSalle`, `creerEnseignant`, `creerEtudiant`) génèrent l'identifiant et le renvoient.

| Élément | Identifiant | Règle |
|---|---|---|
| Organisme, tuteur, offre | `ORG-001`, `TUT-001`, `OFF-001` | plus grand numéro existant + 1 |
| Convention, stage | `CONV-001`, `STG-001` | idem |
| Soutenance, salle | `SOUT-001`, `SAL-001` | idem |
| Jury | `JUR-001` | même numéro que sa soutenance (SOUT-007 → JUR-007) ; l'aperçu d'un jury annonce l'identifiant qu'il aura |
| Enseignant | `ENS-001` | idem (code propre au module, le noyau n'en a pas) |
| Étudiant | `UIN-AAAA-NNN` | `Matricule::Generateur` du noyau, année + dernier numéro de l'année |

Unicité : un identifiant généré est toujours différent de tous ceux qui existent. Un échec de création
ne consomme aucun numéro. **Limite assumée** : si on annule la soutenance portant le plus grand numéro,
ce numéro peut être réattribué plus tard (aucun compteur n'est conservé hors des données).

Les méthodes `ajouter…` / `planifierSoutenance(id, …)`, qui reçoivent un identifiant déjà fixé, restent
disponibles : elles servent au rechargement des CSV et aux tests. Dans le menu, les éléments existants
sont désignés par **choix dans une liste numérotée** (jamais par un identifiant tapé).

## 3 ter. Protection des fichiers CSV

- Chaque fichier est signé par un **HMAC-SHA256** (le nom du fichier fait partie du message) ; les
  signatures sont dans `integrite.hmac`.
- L'import vérifie les signatures **avant** de lire quoi que ce soit : un fichier modifié à la main,
  tronqué, remplacé par un autre fichier signé, ou un fichier de signatures falsifié/absent est refusé
  (`IntegriteFichier`). Les données déjà en mémoire ne sont pas touchées.
- L'export écrit des fichiers temporaires, les passe en **lecture seule**, puis les renomme : un
  échec en cours d'écriture ne laisse pas de fichiers à moitié écrits.
- Les modifications de données se font donc uniquement par l'application ; les CSV restent lisibles
  dans un tableur pour consultation.

Limites : la clé de signature est dans le code source (le projet est ouvert) : cela protège contre les
erreurs et les modifications manuelles, pas contre quelqu'un qui lirait le code pour recalculer les
signatures. Git ne conserve pas le bit « lecture seule » : après un `git clone`, ce sont les signatures qui
protègent. Une ancienne version des fichiers (signée) reste acceptée.

## 4. Erreurs

Toutes dérivent de `uin::ErreurUIN` : `DonneeInvalide`, `EntiteIntrouvable`, `TransitionStageInterdite`,
`ConflitSoutenance`, `JuryInvalide` (module) ; `ConflitDonnees`, `ErreurFichier`, `FormatInvalide` (noyau).

## 5. Choix pris face aux ambiguïtés (à valider avec l'enseignant)

1. **Grade minimal du président** : maître de conférences (`GestionStages(Grade)` permet de le changer).
2. **Conflit d'intérêts** : une même personne ne peut cumuler deux rôles ; l'encadrant du jury est toujours celui de la convention.
3. **Identifiant d'enseignant** : le noyau n'en a pas ; le module utilise un code (`ENS-001`) déclaré via `enregistrerEnseignant`.
4. **Transitions** : strictement linéaires, sans retour ni annulation.
5. **Soutenance** : exige un stage au-delà de « Proposé » ; passer à « Soutenu » exige une soutenance planifiée.
6. **Chevauchement** : intervalles [début, fin[ — deux soutenances qui s'enchaînent sont acceptées.
7. **Une convention par étudiant** et une seule soutenance par stage.
8. **Identifiants** : voir § 3 bis (numéros réattribuables après annulation ; jury numéroté comme sa soutenance).
9. **CSV** : séparateur `;`, UTF-8 avec BOM (compatibilité Excel). Les étudiants sont re-déclarés dans `etudiants.csv` (matricule + nom) car le noyau n'a pas de fichier d'étudiants isolé ; en usage réel, `enregistrerPromotion` les alimente depuis le noyau.

## 6. Diagramme de classes (simplifié)

```
uin::Personne <|-- Tuteur
Organisme 1 -- * Tuteur ; Organisme 1 -- * OffreStage
ConventionStage --> Matricule, Organisme, Tuteur, code enseignant
Stage --> ConventionStage ; Stage has EtatStage
Jury *-- 3 MembreJury ; Soutenance --> Stage, Jury
PlanificateurSoutenances o-- * Soutenance
GestionStages o-- tables de tous les objets + PlanificateurSoutenances
PersistanceCsv ..> GestionStages
```
