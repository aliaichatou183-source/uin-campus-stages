# Journal de bord de l'équipe

## 2026-12-09 — Initialisation du squelette

- Réception de l'archive UIN-Campus, copie de travail propre, ajout de `modules/stages/`.
- Interfaces posées, règles métier à implémenter.

## 2026-12-11 — Audit, implémentation et tests

- Audit du squelette (17 points, voir `docs/audit.md`).
- Implémentation de toutes les classes, du service `GestionStages`, de la persistance CSV et du menu console.
- 4 exécutables de tests (CTest) ; compilation GCC 14 sans avertissement ; sanitizers sans signalement.
- Constat : le noyau exige GCC ≥ 14 (`<print>`).
- Décisions à valider avec l'enseignant : grade minimal du président, identifiant des enseignants, règle « Soutenu ⇒ soutenance planifiée » (voir `docs/conception.md` §5).
- À faire : relire le cahier des charges officiel face à `docs/conception.md`, puis répartir les « Reste à faire » de `docs/repartition-taches.md`.
- Contrôles supplémentaires : les tests échouent bien quand on casse volontairement le code (chevauchement, grade, transitions) ; relecture `clang-tidy` (aucune erreur, remarques de style restantes listées dans `docs/audit.md`).
- Limite : le cahier des charges officiel (PDF) n'était pas dans l'archive de travail ; les règles ont été déduites de l'énoncé.

## 2026-12-12 — Révision 2 (retours après essai)

- Identifiants générés automatiquement partout (méthodes `creer…`), menus par listes numérotées.
- Salles : classe `Salle`, liste des salles, salles libres sur un créneau.
- CSV : signatures HMAC-SHA256, lecture seule, écriture atomique, import refusé si un fichier est modifié à la main.
- 5 exécutables de tests ; contrôles par mutation ; détails dans `docs/audit.md` (Révision 2).
- Attention : les anciennes sauvegardes ne se rechargent plus (pas de signature) ; refaire une sauvegarde.
