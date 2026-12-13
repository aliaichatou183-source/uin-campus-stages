# Avancement des fonctionnalités

Légende : ✅ terminé et testé · 🟡 partiel · ⬜ non fait

| Réf. | Fonctionnalité | État | Remarques |
|---|---|---|---|
| STG-01 | Organismes, tuteurs, offres | ✅ | Pas de modification/suppression (hors adresse et description) |
| STG-02 | Conventions | ✅ | Une convention par étudiant (choix à confirmer) ; pas de gestion de signature distincte |
| STG-03 | Suivi des états | ✅ | Cycle linéaire uniquement ; « Soutenu » exige une soutenance planifiée |
| STG-04 | Jurys | 🟡 | Rôles, grade du président, conflits d'intérêts (personnes distinctes). Grade minimal et définition exacte du conflit d'intérêts **à confirmer** |
| STG-05 | Planification | ✅ | Conflits de salle et de jury, salles déclarées, agendas |
| — | Identifiants automatiques | ✅ | Tous les éléments ; numéro réattribuable après annulation de la dernière soutenance |
| — | Gestion des salles | ✅ | Déclarer, lister, salles libres sur un créneau ; pas de modification/suppression de salle |
| — | Persistance CSV | ✅ | 9 fichiers + signatures ; l'import remplace tout le contenu ; étudiants/enseignants dupliqués dans le CSV du module |
| — | Protection des CSV | 🟡 | Signatures + lecture seule ; ne résiste pas à quelqu'un qui recalculerait les signatures depuis le code |
| — | Menu console | 🟡 | Pas de modification/suppression d'objets, pas de liste filtrée |
| — | Tests | ✅ | 5 exécutables, 100 % de réussite ; contrôlés par mutation ; sanitizers OK |
| Avancé | Notation pondérée | ⬜ | Volontairement non commencée |
| Avancé | Procès-verbaux | ⬜ | idem |
| Avancé | Rappels | ⬜ | idem |
| Avancé | Équilibrage de charge des encadrants | ⬜ | idem (l'agenda d'un enseignant existe déjà) |
| — | Diagramme de classes | 🟡 | Tableau des relations dans `conception.md` ; schéma graphique à produire par l'équipe |

## Limites connues

- Les étudiants du noyau sont connus du module via `enregistrerPromotion` ou saisie ; le module ne lit pas
  le fichier JSON du noyau.
- Les UE d'un enseignant ne sont pas conservées dans le CSV (seul le grade, le nom et la spécialité le sont).
- Une soutenance a une seule date ; pas de gestion de jours fériés ni d'horaires d'ouverture des salles.
- Pas de protection contre l'injection de formules dans un tableur (un champ commençant par `=`).
- Git ne conserve pas la lecture seule : après un clone, seules les signatures protègent les CSV.
- Les sauvegardes faites avant la révision 2 ne sont plus chargeables (pas de signature).
