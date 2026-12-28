# UIN-Campus — Stages et soutenances

**Projet intégrateur de Programmation Orientée Objet en C++ — Sujet 8**

Ce dépôt conserve le socle UIN-Campus fourni par l'enseignant et lui ajoute le module `modules/stages/`, consacré à la gestion des stages et des soutenances.

---

## 1. État du projet

Les fonctionnalités obligatoires STG-01 à STG-05 sont implémentées, testées et utilisables via un menu console.

- État détaillé et limites : `docs/avancement.md`
- Conception et architecture : `docs/conception.md`
- Répartition des tâches : `docs/repartition-taches.md`
- Audit et corrections : `docs/audit.md`

Les fonctionnalités avancées ne sont pas réalisées.

## 2. Équipe du projet

- **Dépôt GitHub :** `aliaichatou183-source/uin-campus-stages`
- **Membre 1 :** Ali Bouryé Aïchatou (`aliaichatou183-source`) — suivi des stages et jurys.
- **Membre 2 :** Moussa Tankari Chamssiya (`chamsisi-lab`) — organismes et conventions.
- **Membre 3 :** Sabiou Godi Fatchima (`Fatchima20`) — soutenances et planification.
- **Enseignant :** Mohamed Moubarak.

## 3. Prérequis

Pour compiler et exécuter le projet, les outils suivants sont nécessaires :

- GCC 14 ou plus récent (le noyau utilise `<print>`, absent de GCC 13).
- CMake 3.25 ou plus récent.
- Ninja.
- Accès réseau lors de la première configuration pour le téléchargement de `nlohmann/json`.

Si `g++ --version` affiche une version inférieure à 14, installer `g++-14` et utiliser `CXX=g++-14` devant la commande de configuration.

Outils supplémentaires pour les livrables :

- **GCOVR** : génération du rapport de couverture.
- **Doxygen** : génération de la documentation technique.
- **Graphviz** : génération des diagrammes de relations entre classes.

Installation sur Debian / Parrot OS :

```bash
sudo apt update
sudo apt install gcovr doxygen graphviz
```

## 4. Compiler, exécuter et tester

Depuis la racine du dépôt :

### Configuration

```bash
cmake --preset debug
```

### Compilation

```bash
cmake --build --preset debug
```

### Exécution des tests

```bash
ctest --preset debug --output-on-failure
```

Le projet comporte cinq exécutables de tests couvrant les principales fonctionnalités :

- `test_organismes.cpp` : organismes, offres, tuteurs et conventions.
- `test_suivi.cpp` : suivi des stages et gestion des jurys.
- `test_soutenances.cpp` : salles et planification des soutenances.
- `test_identifiants.cpp` : génération des identifiants.
- `test_persistance.cpp` : sauvegarde et chargement des données CSV.

Les résultats doivent être vérifiés après chaque modification importante.

### Lancement des applications

Application Stages :

```bash
./build/debug/modules/stages/uin-stages
```

Application Stages avec le dossier de données de démonstration :

```bash
./build/debug/modules/stages/uin-stages modules/stages/donnees/demo
```

Application du noyau UIN-Campus :

```bash
./build/debug/app/uin-campus
```

Pour une compilation optimisée, remplacer `debug` par `release`.

---

## 5. Livrables du Jalon 3 — Livraison finale (S7)

Cette section présente les éléments à fournir pour la livraison finale du projet.

### 5.1. Code source et version finale

**Éléments attendus :**

- Code source complet du projet.
- Intégration des travaux des trois membres.
- Historique Git lisible et partagé.
- Intégration continue (CI) réussie.
- Étiquette Git `v2.0` identifiant la version finale.

**Emplacement :**

Le code source est disponible dans les dossiers :

```text
modules/stages/include/
modules/stages/src/
modules/stages/app/
```

Le noyau initial UIN-Campus est conservé dans son emplacement d'origine.

**Vérifier l'historique Git :**

```bash
git log --oneline --graph --all
```

Afficher les auteurs et les messages des commits :

```bash
git log --format="%h | %an | %s" --all
```

Afficher les branches :

```bash
git branch -a
```

**Créer l'étiquette finale :**

À effectuer uniquement lorsque le code, les tests et la CI sont validés et que les modifications finales sont fusionnées dans `main`.

```bash
git switch main
git pull origin main
git tag -a v2.0 -m "Version finale du projet UIN-Campus"
git push origin v2.0
```

Vérifier les étiquettes :

```bash
git tag
```

Le tag `v2.0` doit apparaître.

### 5.2. Tests et rapport de couverture

**Éléments attendus :**

- Suite complète de tests.
- Rapport de couverture `couverture.html`.
- Captures d'écran de la CI.

**Emplacement des tests :**

Les fichiers de tests sont conservés dans le dossier de tests du module Stages :

```text
modules/stages/tests/
```

Les cinq fichiers de tests sont :

```text
test_organismes.cpp
test_suivi.cpp
test_soutenances.cpp
test_identifiants.cpp
test_persistance.cpp
```

**Exécuter les tests :**

```bash
ctest --preset debug --output-on-failure
```

**Générer le rapport de couverture :**

La couverture doit être calculée à partir d'une compilation réalisée avec les options de couverture activées.

Configuration :

```bash
cmake -S . -B build/coverage \
-G Ninja \
-DCMAKE_BUILD_TYPE=Debug \
-DCMAKE_CXX_FLAGS="--coverage -O0 -g" \
-DCMAKE_EXE_LINKER_FLAGS="--coverage"
```

Compilation :

```bash
cmake --build build/coverage
```

Exécution :

```bash
ctest --test-dir build/coverage --output-on-failure
```

Génération du rapport :

```bash
mkdir -p docs/livrables

gcovr --root . \
--html-details docs/livrables/couverture.html \
--exclude 'build/.*' \
--exclude '.*tests/.*'
```

Consultation :

```bash
firefox docs/livrables/couverture.html
```

Le rapport permet de consulter les fichiers analysés, les lignes couvertes et les parties du code qui ne sont pas exécutées par les tests.

**Captures de la CI :**

Les captures doivent provenir de l'exécution réelle du workflow GitHub Actions.

Emplacement :

```text
docs/livrables/captures-ci/
```

Organisation recommandée :

```text
captures-ci/
├── 01-workflow.png
├── 02-compilation.png
├── 03-tests.png
└── 04-resultat-final.png
```

Les captures doivent montrer :

1. L'exécution du workflow.
2. La réussite de la compilation.
3. La réussite des cinq tests.
4. Le statut final vert de la CI.

Le workflow CI est conservé dans :

```text
.github/workflows/ci.yml
```

Consultation sur GitHub : ouvrir le dépôt, puis sélectionner l'onglet **Actions**.

### 5.3. Documentation technique Doxygen

**Éléments attendus :**

- Documentation Doxygen générée.
- Fichier de configuration `Doxyfile`.
- Code source suffisamment commenté.

**Emplacement :**

```text
Doxyfile
docs/
└── doxygen/
    └── html/
        ├── index.html
        ├── annotated.html
        ├── files.html
        └── ...
```

Le dossier `html/` contient l'ensemble des fichiers nécessaires à la consultation de la documentation.

**Installer Doxygen et Graphviz :**

```bash
sudo apt install doxygen graphviz
```

**Créer le fichier de configuration si nécessaire :**

```bash
doxygen -g Doxyfile
```

Configurer notamment :

```ini
PROJECT_NAME = "UIN-Campus - Stages et soutenances"

OUTPUT_DIRECTORY = docs/doxygen

INPUT = modules/stages/include modules/stages/src modules/stages/app

RECURSIVE = YES
EXTRACT_ALL = YES

GENERATE_HTML = YES
GENERATE_LATEX = NO

HAVE_DOT = YES
UML_LOOK = YES
```

**Générer la documentation :**

```bash
doxygen Doxyfile
```

**Consulter la documentation :**

```bash
firefox docs/doxygen/html/index.html
```

La documentation permet de consulter les classes, les fichiers, les méthodes et les relations entre les classes.

Pour la livraison, conserver le dossier HTML complet et le fichier `Doxyfile`. Ne pas remettre uniquement `index.html`.

### 5.4. Jeux de données d'exemple

**Emplacement :**

```text
modules/stages/donnees/demo/
```

Ce dossier contient les fichiers CSV de démonstration utilisés par l'application.

Exemples :

- `organismes.csv`
- `offres.csv`
- `tuteurs.csv`
- `conventions.csv`
- `stages.csv`
- `soutenances.csv`
- `salles.csv`
- `enseignants.csv`
- `etudiants.csv`

Les données sont accompagnées de leur mécanisme d'intégrité.

**Lancer l'application avec les données de démonstration :**

```bash
./build/debug/modules/stages/uin-stages modules/stages/donnees/demo
```

**Important :** les CSV sont signés et protégés par un mécanisme d'intégrité. Ne pas les modifier manuellement. Effectuer les modifications à travers l'application.

### 5.5. Rapport final

**Élément attendu :**

Un rapport de 15 à 20 pages respectant le plan officiel de l'annexe B du cahier des charges.

**Emplacement recommandé :**

```text
docs/rapport.md
```

Le rapport doit notamment présenter :

- Le contexte et la problématique.
- Les objectifs du projet.
- L'analyse des besoins.
- La conception et l'architecture.
- Le diagramme de classes UML.
- Les fonctionnalités développées.
- La répartition du travail.
- Les tests et leurs résultats.
- Les difficultés rencontrées.
- Les limites et les perspectives.
- La conclusion.

Le rapport doit respecter le plan et les exigences exactes de l'annexe B.

### 5.6. Demandes de modification du socle UIN-Campus

**Élément attendu :**

Une liste justifiée des demandes de modification du socle fourni par l'enseignant, conformément à l'annexe D.

> Aucune demande de modification du socle UIN-Campus n'a été formulée.

Le contenu doit correspondre à la réalité des échanges et du travail de l'équipe.



---

## 6. Organisation générale des livrables

L'organisation recommandée pour la livraison finale est la suivante :

```text
uin-campus-stages/
│
├── .github/
│   └── workflows/
│       └── ci.yml
│
├── modules/
│   └── stages/
│       ├── include/
│       ├── src/
│       ├── app/
│       ├── tests/
│       └── donnees/
│           └── demo/
│
├── docs/
│   ├── conception.md
│   ├── repartition-taches.md
│   ├── audit.md
│   ├── avancement.md
│   │
│   ├── doxygen/
│   │   └── html/
│   │
│   ├── livrables/
│   │   ├── couverture.html
│   │   ├── captures-ci/
│   │   └── modifications-socle.md
│   │
│   ├── rapport/
│   │   └── rapport-final.pdf
│   │
│   └── soutenance/
│       ├── presentation.pptx
│       └── support-presentation.pdf
│
├── Doxyfile
├── README.md
├── JOURNAL.md
└── CMakeLists.txt
```

Cette organisation sert de référence pour regrouper les documents et les preuves de livraison. Les fichiers doivent être ajoutés lorsqu'ils sont effectivement produits.

---

## 7. À savoir

- Les identifiants (ORG-001, STG-001, SOUT-001, SAL-001, ENS-001, UIN-AAAA-NNN…) sont générés par le programme ; on n'en saisit jamais.
- Les CSV sont signés et protégés par un mécanisme d'intégrité. Ne pas les modifier manuellement.
- Le dossier `build/` contient les fichiers générés par la compilation et n'a pas besoin d'être inclus dans la livraison source.
- La documentation Doxygen doit être régénérée après les modifications importantes du code.
- Le rapport de couverture doit être généré après une compilation et une exécution des tests avec les options de couverture activées.
- Le tag `v2.0` doit être créé uniquement après validation de la version finale.
- Les captures de la CI doivent montrer les résultats réels de GitHub Actions.

## 8. Documentation complémentaire

Les documents complémentaires sont disponibles dans :

```text
docs/conception.md
docs/repartition-taches.md
docs/audit.md
docs/avancement.md
JOURNAL.md
modules/stages/README.md
```

---

## 9. Git : gestion et publication du projet

### Vérifier l'état du dépôt

```bash
git status
```

### Consulter les branches

```bash
git branch -a
```

### Consulter l'historique

```bash
git log --oneline --graph --all
```

### Ajouter et enregistrer des modifications

```bash
git add .
git commit -m "Description claire de la modification"
git push origin main
```

### Gestion du travail en équipe

Chaque membre travaille sur sa branche dédiée, puis propose ses modifications par Pull Request vers `main`.

Les modifications sont intégrées après vérification et validation.

### Publication de la version finale

Une fois toutes les vérifications terminées :

```bash
git switch main
git pull origin main
git tag -a v2.0 -m "Version finale du projet"
git push origin v2.0
```

---

**Fin du README — UIN-Campus : Stages et soutenances**

Projet intégrateur de Programmation Orientée Objet en C++ — Sujet 8.
