# Module Stages et soutenances (sujet 8)

Module C++23 du projet intégrateur UIN-Campus. Il **étend** le noyau (`uin::core`) sans le modifier :
il réutilise `uin::Matricule`, `uin::Enseignant`, `uin::Grade`, `uin::Personne` (dont `Tuteur` hérite)
et les erreurs `uin::ErreurUIN`.

## Architecture

```
app/main.cpp  ->  services/ (GestionStages, PersistanceCsv)  ->  domaine  ->  noyau UIN-Campus
```

| Dossier | Contenu |
|---|---|
| `include/uincampus/stages/commun/` | erreurs, `Date`, `Heure`, validation, alias de types, génération d'identifiants, SHA-256/HMAC |
| `.../organismes/` | `Organisme`, `OffreStage`, `Tuteur`, `ConventionStage` (Membre 1) |
| `.../suivi/` | `EtatStage`, `Stage`, `Jury` (Membre 2) |
| `.../soutenances/` | `Salle`, `Soutenance`, `PlanificateurSoutenances` (Membre 3) |
| `.../services/` | `GestionStages`, `PersistanceCsv` (intégration) |
| `src/` | implémentations, même découpage |
| `app/` | menu console + jeu de démonstration |
| `tests/`, `donnees/` | tests et données CSV |

Le domaine ne dépend ni de la console ni du CSV.

## Construire, lancer, tester (Linux)

Voir le `README.md` à la racine du dépôt.

## Répartition et conception

`docs/repartition-taches.md`, `docs/conception.md`, `docs/audit.md`.
