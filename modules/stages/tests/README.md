# Tests du module Stages

Aucune bibliothèque externe : l'outillage minimal est dans `outils_test.hpp`
(`Verificateur`, `jeuDeBase`). Chaque exécutable renvoie 0 si tout passe, 1 sinon.

| Exécutable | Propriétaire | Contenu |
|---|---|---|
| `test_stages_organismes` | Membre 1 | dates, organisme, offre, tuteur, convention, références et unicité |
| `test_stages_suivi` | Membre 2 | transitions d'état autorisées/interdites, stage, jury valide/invalide |
| `test_stages_soutenances` | Membre 3 | heures, chevauchements, conflits de salle et de jury, agendas, salles (liste, salles libres) |
| `test_stages_identifiants` | Intégration | génération et unicité des identifiants (ORG-, STG-, SOUT-, JUR-, UIN-AAAA-…) |
| `test_stages_persistance` | Intégration | SHA-256/HMAC, aller-retour CSV, protection (lecture seule, signatures, altérations refusées), fichiers incorrects, données de démo |

Lancer depuis la racine du dépôt :

```bash
ctest --preset debug -V        # -V : affiche chaque vérification [OK] / [ÉCHEC]
```

Règle d'équipe : toute nouvelle règle métier s'accompagne d'au moins un test du cas valide et
d'un test du cas refusé, dans le fichier de son propriétaire.
