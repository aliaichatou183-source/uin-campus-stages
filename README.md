# UIN-Campus — Stages et soutenances

Projet intégrateur de POO C++ — Sujet 8. Le dépôt conserve le socle UIN-Campus fourni par
l'enseignant et lui ajoute le module `modules/stages/`.

## État du projet

Fonctionnalités obligatoires STG-01 à STG-05 implémentées, testées et utilisables via un menu console
(détail et limites : `docs/avancement.md`). Les fonctionnalités avancées ne sont pas réalisées.

## Équipe

- Dépôt : `aliaichatou183-source/uin-campus-stages`
- Membre 1 : `aliaichatou183-source` — organismes et conventions
- Membre 2 : `chamsisi` — suivi des stages et jurys
- Membre 3 : `Fatchima20` — soutenances et planification

## Prérequis

GCC **14 ou plus récent** (le noyau utilise `<print>`, absent de GCC 13), CMake 3.25+, Ninja, accès réseau
au premier `cmake` (téléchargement de nlohmann/json). Si `g++ --version` affiche moins de 14,
installez `g++-14` et ajoutez `CXX=g++-14` devant la commande de configuration.

## Compiler, exécuter, tester

```bash
cmake --preset debug                  # configuration (sanitizers activés)
cmake --build --preset debug          # compilation du noyau et du module
ctest --preset debug                  # 5 exécutables de tests
./build/debug/modules/stages/uin-stages              # application Stages
./build/debug/modules/stages/uin-stages modules/stages/donnees/demo   # dossier CSV à utiliser
./build/debug/app/uin-campus          # application du noyau (inchangée)
```

Version optimisée : remplacer `debug` par `release`.

## À savoir

- Les identifiants (ORG-001, STG-001, SOUT-001, SAL-001, ENS-001, UIN-AAAA-NNN…) sont **générés par le programme** ; on n'en saisit jamais.
- Les CSV sont signés et en lecture seule : ne les modifiez pas à la main (le chargement serait refusé). Passez par l'application.

## Documentation

`docs/conception.md` (classes et choix), `docs/repartition-taches.md` (qui fait quoi),
`docs/audit.md` (audit et corrections), `docs/avancement.md` (fait / partiel / restant, limites), `JOURNAL.md`, `modules/stages/README.md`.

## Git : initialiser et publier (à faire après vérification)

```bash
cd uin-campus-stages
git init -b main
git add .
git status                      # vérifier : ni build/, ni .cache/
git commit -m "Squelette finalisé du module Stages et soutenances"
# créer d'abord le dépôt vide « uin-campus-stages » sur GitHub (sans README), puis :
git remote add origin git@github.com:aliaichatou183-source/uin-campus-stages.git
git push -u origin main
# branches de travail
git switch -c membre1/organismes    # Membre 1 (idem membre2/suivi-jurys, membre3/soutenances)
```
