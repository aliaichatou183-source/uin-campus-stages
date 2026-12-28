UIN-Campus – Gestion des stages et des soutenances
Rapport final (plan de l’Annexe B)
Université Islamique du Niger (UIN)
Module : Programmation Orientée Objet en C++ moderne – Année universitaire 2026-2027
Enseignant : Mohamed Moubarak Samsoudine Boureima
Groupe : Ali Bouryé Aïchatou, Moussa Tankari Chamssiya, Sabiou Godi Fatchima
Projet intégrateur UIN-Campus – Sujet 8 : Stages et soutenances

Sommaire
1.  Introduction : contexte, objectifs, périmètre réalisé
2.  Analyse : acteurs, cas d’utilisation, règles métier
3.  Conception : diagramme de classes, responsabilités et invariants, relations et propriété, hiérarchie, généricité et concepts, patrons de conception, gestion des erreurs et garanties, persistance
4.  Réalisation : organisation du code, points techniques remarquables, difficultés et solutions
5.  Qualité : stratégie de test, couverture, outils, intégration continue, revue croisée
6.  Bilan : écarts avec la conception, limites, perspectives
7.  Annexes : demandes de modification du socle, déclaration d’usage d’outils d’assistance, sources citées
1. Introduction
1.1 Contexte
Le projet intégrateur UIN-Campus consiste à faire évoluer un socle logiciel fourni par l’enseignant. Ce socle, écrit en C++23, gère une promotion d’étudiants : unités d’enseignement (UE), notes, moyennes, mentions, classement, sauvegarde au format JSON. Chaque groupe réalise un module intégré à ce socle, et non un programme indépendant. Notre groupe traite le sujet 8 : Stages et soutenances.
Le module vit dans le dossier modules/stages/ du dépôt. Il réutilise les classes du socle (Personne, Enseignant, Etudiant, Matricule, Grade, la hiérarchie d’erreurs) sans les modifier ni les dupliquer.
1.2 Problème et objectifs
Dans une université, le suivi des stages fait intervenir de nombreux acteurs : l’étudiant, l’organisme d’accueil, son tuteur, l’enseignant encadrant, puis un jury. Quand ces informations sont dispersées, on risque des oublis, des conventions incohérentes, des états de stage faux et surtout des conflits de planning (une salle ou un enseignant réservé deux fois).
Objectif principal : centraliser et sécuriser la gestion des stages, de la signature de la convention jusqu’à la soutenance, en refusant automatiquement les situations incohérentes.
Objectifs pédagogiques : appliquer les notions du cours (encapsulation, invariants de classe, héritage et classe abstraite, surcharge d’opérateurs, exceptions, gestion de la propriété sans pointeurs bruts, généricité) dans un projet réaliste à trois, avec CMake, des tests et des outils de qualité.
1.3 Périmètre réalisé
Le cahier des charges impose cinq fonctionnalités obligatoires, que nous avons placées dans le périmètre. Les fonctionnalités avancées étaient explicitement secondaires et n’ont pas été commencées.
Réf.	Fonctionnalité	Contenu
STG-01	Organismes et offres	Gérer organismes d’accueil, tuteurs et offres de stage
STG-02	Conventions	Relier étudiant, organisme, tuteur et encadrant ; dates et sujet
STG-03	Suivi des stages	Six états, transitions contrôlées
STG-04	Jurys	Président, rapporteur, encadrant ; grade du président ; conflits d’intérêts
STG-05	Planification	Soutenances sans conflit de salle ni de jury
À ces cinq fonctionnalités s’ajoutent, à la demande de l’équipe après un premier essai du programme : des identifiants générés automatiquement, la gestion des salles (déclarer, lister, trouver les salles libres sur un créneau) et la protection des fichiers CSV contre les modifications manuelles.
Hors périmètre : notation pondérée, génération de procès-verbaux, rappels, équilibrage de la charge des encadrants, interface graphique, base de données, comptes utilisateurs et droits d’accès, modification ou suppression d’objets déjà créés (hors adresse d’un organisme et description d’une offre).
Note de lecture : les mesures chiffrées de ce rapport (tests, tailles de code) ont été relevées sur la version complète de référence du module. [À COMPLÉTER AVANT REMISE : relancer les mesures sur le code final du dépôt et reporter les valeurs obtenues, voir section 5.2.]
2. Analyse
2.1 Acteurs
Acteur	Rôle dans le système	Interaction avec le programme
Gestionnaire (administration, scolarité)	Saisit et consulte les données de stage	Seul utilisateur du programme : il pilote le menu console
Enseignant encadrant	Suit le stage ; siège dans le jury en tant qu’encadrant	Désigné dans la convention (code enseignant)
Enseignant président ou rapporteur	Siège dans le jury	Désigné lors de la planification
Étudiant stagiaire	Effectue le stage, soutient	Désigné par son matricule (du socle)
Tuteur d’organisme	Suit l’étudiant sur place	Enregistré, rattaché à un organisme
Organisme d’accueil	Propose des offres, accueille	Enregistré avec ses coordonnées
Le programme n’a ni authentification ni rôles : un seul type d’utilisateur agit, les autres acteurs sont des entités du modèle.
2.2 Cas d’utilisation
Tous les cas sont déclenchés par le gestionnaire depuis le menu console.
N°	Cas d’utilisation	Condition préalable	Résultat
UC1	Enregistrer un enseignant ou un étudiant (référentiel)	–	Code ENS-nnn ou matricule UIN-AAAA-nnn attribué
UC2	Créer un organisme	–	Identifiant ORG-nnn
UC3	Créer un tuteur	Organisme existant	Identifiant TUT-nnn
UC4	Créer une offre de stage	Organisme existant	Identifiant OFF-nnn
UC5	Établir une convention	Étudiant sans convention, organisme, tuteur de cet organisme, encadrant	Identifiant CONV-nnn
UC6	Créer le stage d’une convention	Convention sans stage	Stage STG-nnn à l’état « Proposé »
UC7	Faire avancer l’état d’un stage	Stage existant	Nouvel état, ou refus si la transition est interdite
UC8	Déclarer une salle	–	Identifiant SAL-nnn
UC9	Lister les salles, trouver les salles libres sur un créneau	–	Liste affichée
UC10	Planifier une soutenance	Stage dont la convention est signée, salle libre	Soutenance SOUT-nnn et jury JUR-nnn, ou refus motivé
UC11	Annuler une soutenance	Soutenance existante	Créneau libéré
UC12	Tester la composition d’un jury	Stage existant	Jury valide ou motif du refus
UC13	Consulter l’agenda d’une salle ou d’un enseignant	–	Soutenances triées par date et heure
UC14	Sauvegarder, charger, charger la démonstration	–	Fichiers CSV signés, ou refus si modifiés
2.3 Règles métier
Le tableau liste les règles appliquées par le programme. La colonne « Origine » distingue ce que l’énoncé impose (Énoncé) de ce que nous avons décidé nous-mêmes faute de précision (Choix). Les choix sont à confirmer avec le cahier des charges officiel.
N°	Règle	Origine	Appliquée par
RG1	Chaque élément créé reçoit un identifiant généré par le système, unique	Demande équipe	GestionStages
RG2	Les champs obligatoires ne sont jamais vides (identifiants, noms, sujet…)	Énoncé	constructeurs du domaine
RG3	Une offre a une durée strictement positive	Choix	OffreStage
RG4	La date de fin d’une convention suit strictement la date de début	Choix	ConventionStage
RG5	Le tuteur d’une convention appartient à l’organisme de la convention	Choix	GestionStages
RG6	Un étudiant a au plus une convention ; une convention a au plus un stage	Choix	GestionStages
RG7	Un stage suit le cycle : Proposé, Convention signée, En cours, Rapport déposé, Soutenu, Validé ; aucun saut ni retour	Énoncé (états), Choix (linéarité)	EtatStage, Stage
RG8	On ne passe à « Soutenu » que si une soutenance est planifiée	Choix	GestionStages
RG9	Un jury a un président, un rapporteur et un encadrant, trois personnes différentes	Énoncé	Jury
RG10	Le président a un grade au moins égal au grade minimal (maître de conférences par défaut)	Énoncé (principe), Choix (valeur)	Jury
RG11	L’encadrant du jury est celui de la convention	Choix	GestionStages
RG12	On ne planifie pas la soutenance d’un stage encore « Proposé »	Choix	GestionStages
RG13	Une salle ne peut pas être occupée par deux soutenances en même temps ; enchaîner deux soutenances sans pause est autorisé	Énoncé	PlanificateurSoutenances
RG14	Un enseignant ne peut pas siéger dans deux soutenances en même temps	Énoncé	PlanificateurSoutenances
RG15	Une soutenance dure de 1 à 480 minutes et finit avant minuit ; un stage a au plus une soutenance	Choix	Soutenance, planificateur
RG16	Les salles ont un nom unique	Choix	PlanificateurSoutenances
RG17	Un fichier CSV modifié hors de l’application est refusé au chargement	Demande équipe	PersistanceCsv
3. Conception
3.1 Vue d’ensemble et diagramme de classes
L’architecture respecte l’organisation en couches imposée : application, services, domaine, noyau UIN-Campus. Le domaine ne dépend ni de la console ni des fichiers.
Couche	Éléments	Rôle
Application	main.cpp (menus), demo.cpp	Saisies et affichage, aucune règle métier
Services	GestionStages, PersistanceCsv	Coordination des objets, règles entre objets, fichiers
Domaine	Organisme, OffreStage, Tuteur, ConventionStage, Stage, Jury, Salle, Soutenance, PlanificateurSoutenances, Date, Heure	Objets valides dès leur construction
Noyau (fourni)	Personne, Enseignant, Etudiant, Matricule, Grade, erreurs	Réutilisé tel quel
Figure 1 – Diagramme de classes du module.
  


3.2 Responsabilités et invariants
Chaque classe du domaine a une responsabilité unique et garantit ses invariants dès la construction : un objet invalide ne peut pas exister (une exception est levée sinon).
Classe	Responsabilité	Invariants
Date	Date du calendrier, comparable	La date existe (pas de 31 février), année entre 1900 et 2100
Heure	Heure de la journée, en minutes	De 00:00 à 23:59
Organisme	Structure d’accueil	Identifiant et nom non vides
OffreStage	Proposition de stage d’un organisme	Identifiant, organisme, intitulé non vides ; durée supérieure à 0
Tuteur	Professionnel de l’organisme	Identifiant, nom, prénom, fonction, organisme non vides
ConventionStage	Accord étudiant, organisme, tuteur, encadrant	Champs non vides ; fin postérieure au début
EtatStage	Les six états et leurs transitions	Un seul successeur par état
Stage	Dossier de suivi	Identifiants et intitulé non vides ; l’état n’avance que d’un cran
Jury	Trois membres de rôles distincts	Rôles conformes à leur position ; trois codes distincts ; grade du président suffisant
Salle	Salle de soutenance	Identifiant et nom non vides
Soutenance	Créneau, salle et jury d’un stage	Identifiants non vides ; durée de 1 à 480 minutes ; fin avant minuit
PlanificateurSoutenances	Agenda et registre des salles	Pas de double réservation de salle ou de membre ; salle déclarée ; une soutenance par stage
GestionStages	Service de coordination	Toute référence pointe vers un objet existant ; unicité des identifiants
PersistanceCsv	Sauvegarde et rechargement	Rechargement tout ou rien ; signatures valides
3.3 Relations et propriété
Principe retenu : les objets sont stockés par valeur dans des conteneurs standard (std::map, std::vector). Il n’y a aucun pointeur brut, aucun new ni delete dans le module. La propriété est donc simple : GestionStages possède tout ce qu’il contient, et les objets se copient ou se déplacent normalement.
Relation	Type UML	Multiplicité
GestionStages contient organismes, tuteurs, offres, conventions, stages, enseignants	Composition	1 vers 0..*
GestionStages contient le planificateur	Composition	1 vers 1
PlanificateurSoutenances contient salles et soutenances	Composition	1 vers 0..*
Soutenance contient son Jury	Composition	1 vers 1
Jury contient ses MembreJury	Composition	1 vers 3
ConventionStage contient ses deux Date	Composition	1 vers 2
Tuteur, OffreStage, ConventionStage vers Organisme	Association par identifiant	plusieurs vers 1
ConventionStage vers Tuteur et vers l’encadrant	Association par identifiant	plusieurs vers 1
ConventionStage vers l’étudiant (matricule)	Association par identifiant	0..1 vers 1
Stage vers ConventionStage	Association par identifiant	0..1 vers 1
Soutenance vers Stage	Association par identifiant	0..1 vers 1
Soutenance vers Salle	Association par identifiant	plusieurs vers 1
PersistanceCsv, Application vers GestionStages	Dépendance	–
Nous n’utilisons pas d’agrégation au sens UML : aucun objet n’est partagé entre plusieurs propriétaires.
Pourquoi des identifiants plutôt que des pointeurs entre objets ? Les objets restent indépendants, se copient sans risque de pointeur invalide, et se sauvegardent tels quels dans un fichier. C’est le service GestionStages qui vérifie que chaque identifiant désigne un objet existant. Le prix à payer est une recherche par identifiant à chaque accès.
Les accesseurs de PlanificateurSoutenances renvoient des copies (std::optional<Soutenance>, std::vector<Soutenance>) : l’appelant ne peut pas corrompre l’agenda. Ce choix est acceptable ici car les volumes sont faibles.
3.4 Hiérarchie de classes
Hiérarchie polymorphique. Personne (classe abstraite du socle, destructeur virtuel, méthode pure statut()) a pour descendants Enseignant, Etudiant et, dans notre module, Tuteur. Tuteur réutilise le nom, le prénom et nomComplet() du socle et redéfinit statut() (« Tuteur d’organisme »). Il se manipule donc comme une Personne : c’est le polymorphisme demandé.
Hiérarchie d’erreurs. ErreurStage dérive de uin::ErreurUIN (socle) et a six sous-classes : DonneeInvalide, EntiteIntrouvable, TransitionStageInterdite, ConflitSoutenance, JuryInvalide, IntegriteFichier. Un seul catch (const uin::ErreurUIN &) intercepte donc les erreurs du socle et celles du module.
Pas de std::variant. Nous n’en avons pas utilisé, volontairement : les états d’un stage forment une suite linéaire, représentée par une énumération EtatStage et deux fonctions (etatSuivant, transitionAutorisee), ce qui est plus simple et plus lisible. Le jury a trois rôles fixes, modélisés par trois membres nommés plutôt que par une liste de variantes.
3.5 Généricité et concepts
Le module reste volontairement simple sur ce point : il n’y a pas de classe générique, mais plusieurs fonctions et alias génériques là où ils évitent de répéter du code.
Élément	Intérêt
prochainIdentifiant(prefixe, existants) : fonction générique contrainte par le concept std::ranges::input_range	Génère l’identifiant suivant pour n’importe quelle collection d’identifiants (clés d’une map, projection d’un vector)
GestionStages::Table<T> : alias générique de std::map<Identifiant, T, std::less<>>	Une même table pour les organismes, tuteurs, offres, conventions, stages, enseignants ; std::less<> permet de chercher avec un std::string_view sans créer de std::string
inserer<T> et exiger<T> : fonctions génériques internes	Insérer sans doublon, ou retrouver un élément et signaler son absence, quel que soit le type d’objet
pourChaqueLigne(table, traiter) : fonction générique prenant un appelable	Applique un traitement à chaque ligne CSV et rattache toute erreur au fichier et à la ligne
std::span, std::views::keys, std::views::transform	Passer des en-têtes de colonnes sans copie ; projeter les clés d’une table
3.6 Patrons de conception
Nous avons appliqué quelques patrons de façon légère, sans chercher à en ajouter artificiellement.
Patron	Où	Intérêt
Façade	GestionStages	Un point d’entrée unique pour l’application : elle n’a pas besoin de connaître les autres classes pour gérer les règles
Méthode de fabrication	Méthodes creer… de GestionStages	Créent l’objet, lui donnent son identifiant et le renvoient ; l’appelant n’a jamais à inventer un identifiant
Registre (dépôt)	Table<T>, salles du planificateur	Retrouver un objet par son identifiant
Objet valeur	Date, Heure, Salle, MembreJury	Petits objets immuables, comparables, sans identité propre
RAII	Conteneurs standard, fichiers temporaires	Pas de ressource à libérer à la main
Le patron Stratégie est utilisé par le socle (modes d’évaluation des UE), pas par notre module. Nous avons écarté le patron État pour les stages : avec six états linéaires, une énumération est plus simple qu’une hiérarchie de classes.
3.7 Gestion des erreurs et garanties
Les erreurs métier sont des exceptions ; un retour de code ne serait pas pris en compte par l’appelant. Les messages sont explicites et citent les valeurs en cause.
Situation	Exception
Champ vide, date invalide, durée nulle	DonneeInvalide
Référence à un objet inexistant	EntiteIntrouvable
Identifiant ou nom déjà utilisé	ConflitDonnees (socle)
Changement d’état interdit	TransitionStageInterdite
Salle ou enseignant déjà occupé	ConflitSoutenance
Jury non conforme	JuryInvalide
Fichier CSV modifié ou non signé	IntegriteFichier
Fichier absent ou mal formé	ErreurFichier, FormatInvalide (socle)
Garanties offertes (au sens des garanties d’exception du C++) :
• Garantie forte (tout ou rien) : Stage::changerEtat (l’état est inchangé si la transition est refusée), PlanificateurSoutenances::planifier (l’agenda n’est pas modifié en cas de conflit) et PersistanceCsv::importer (les nouvelles données sont construites dans un service neuf, puis déplacées seulement si tout a réussi).
• Un échec de création ne consomme aucun numéro d’identifiant.
• Les accesseurs sont noexcept ou const ; il n’y a pas de destructeur personnalisé, donc aucune fuite possible.
• Les invariants sont vérifiés à la construction : un objet partiellement valide n’existe jamais.
3.8 Persistance
Les données sont sauvegardées dans neuf fichiers CSV (un par type d’objet) et un fichier de signatures.
Fichier	Colonnes
enseignants.csv	code, nom, prénom, grade, spécialité
etudiants.csv	matricule, nom complet
salles.csv	id, nom
organismes.csv	id, nom, adresse, secteur
tuteurs.csv	id, nom, prénom, fonction, id_organisme
offres.csv	id, id_organisme, intitulé, description, durée en semaines
conventions.csv	id, matricule, id_organisme, id_tuteur, code_encadrant, date_debut, date_fin, sujet
stages.csv	id, matricule, id_convention, intitulé, état
soutenances.csv	id, id_stage, date, heure_debut, durée, id_salle, président, rapporteur, encadrant
integrite.hmac	une signature par fichier
Format : UTF-8 avec marque BOM, séparateur « ; », première ligne d’en-têtes, champs entre guillemets si nécessaire, pour que les fichiers s’ouvrent correctement dans un tableur.
Protection de l’intégrité. Chaque fichier est signé par un HMAC-SHA256 (le nom du fichier fait partie du message signé). Au chargement, les signatures sont vérifiées avant d’interpréter le moindre fichier : un fichier modifié à la main, tronqué ou remplacé est refusé. À l’export, les fichiers sont écrits sous un nom temporaire, passés en lecture seule, puis renommés : une erreur en cours d’écriture ne laisse pas de fichier à moitié écrit.
Ordre de rechargement : il suit les dépendances (enseignants et étudiants, salles, organismes, tuteurs, offres, conventions, stages, soutenances), car chaque objet vérifie que ses références existent déjà. Le rechargement passe par les mêmes méthodes que la saisie : les données lues sont donc validées comme des saisies.
Limites assumées : la clé de signature est dans le code source, ce qui protège des modifications accidentelles ou manuelles, mais pas d’une personne qui lirait le code pour recalculer les signatures. Git ne conserve pas le bit « lecture seule » : après un clonage, seules les signatures protègent les fichiers. Une ancienne version signée reste acceptée. Aucune protection n’est prévue contre l’injection de formules dans un tableur (champ commençant par =).
4. Réalisation
4.1 Organisation du code
uin-campus-stages/
├── CMakeLists.txt, CMakePresets.json   construction (presets debug et release)
├── include/uincampus/, src/, app/      socle fourni (non modifié)
├── modules/stages/                     notre module
│   ├── include/uincampus/stages/       en-têtes : commun/, organismes/, suivi/, soutenances/, services/
│   ├── src/                            implémentations (mêmes sous-dossiers)
│   ├── app/                            menu console (main.cpp) et jeu de démonstration (demo.cpp)
│   ├── tests/                          5 exécutables de test + outils_test.hpp
│   └── donnees/demo/                   jeu de démonstration CSV signé
└── docs/, README.md, JOURNAL.md        documentation et journal de bord
Ordre de grandeur du code (version de référence, lignes de code et de commentaires) : le module compte 23 types (classes, structures et énumérations), 19 fichiers d’en-têtes (environ 1 000 lignes), 16 fichiers sources (environ 1 700 lignes), l’application console (environ 800 lignes) et les tests (environ 1 100 lignes). Le socle compte 33 fichiers (environ 2 600 lignes). Ces chiffres sont indicatifs.
Séparation déclaration et implémentation. Chaque classe a un .hpp (contrat, invariants, exceptions documentés) et un .cpp. Le contrat est écrit dans l’en-tête : c’est lui qui sert de spécification pour implémenter ou tester la classe.
4.2 Construction avec CMake
• Le module est une bibliothèque statique uincampus_stages (alias uin::stages) liée publiquement au socle uin::core : le socle ne dépend jamais du module.
• Les options de compilation du socle sont conservées pour le module : -Wall -Wextra -Wpedantic -Wshadow -Wconversion. Aucun avertissement n’a été masqué.
• Un exécutable par domaine de test (test_stages_organismes, suivi, soutenances, identifiants, persistance), enregistrés dans CTest ; enable_testing() a été ajouté au CMakeLists.txt racine pour que ctest fonctionne depuis la racine du build.
• Deux presets : debug (avec AddressSanitizer et UBSan) et release.
• Prérequis : CMake 3.25 minimum et GCC 14 minimum, car le socle utilise l’en-tête <print>.
4.3 Points techniques remarquables
Génération des identifiants. prochainIdentifiant lit le plus grand numéro existant pour un préfixe (ORG, TUT, OFF, CONV, STG, SOUT, SAL, ENS, JUR) et ajoute 1, au format PREFIXE-NNN. Comme le calcul part des identifiants existants, il n’y a aucun compteur à sauvegarder, et le résultat ne peut pas entrer en collision avec un identifiant déjà présent. Les matricules des étudiants utilisent le générateur du socle (Matricule::Generateur), qui numérote par année. L’identifiant d’un jury reprend le numéro de sa soutenance (SOUT-007 donne JUR-007). Limite : si l’on annule la soutenance portant le plus grand numéro, ce numéro pourra être réattribué.
Types Date et Heure. Les dates et heures sont de vrais types validés (et non des chaînes) avec operator<=>, operator== et operator<<. L’opérateur <=> (comparaison à trois voies) génère tous les opérateurs de comparaison. Le constructeur vérifie que la date existe, y compris les années bissextiles.
Détection des chevauchements. Deux créneaux se chevauchent s’ils ont lieu le même jour et si début < fin de l'autre et début de l'autre < fin. Les intervalles sont semi-ouverts : une soutenance qui commence à l’instant exact où une autre se termine est acceptée. La même fonction sert à refuser une salle occupée, un enseignant déjà engagé, et à chercher les salles libres.
Composition du jury. GestionStages::composerJury retrouve le stage, puis sa convention, prend l’encadrant de la convention et lit le grade de chaque enseignant dans le référentiel. Le constructeur de Jury vérifie ensuite les rôles, la distinction des trois personnes et le grade du président. Les règles sont ainsi au bon endroit : celles d’un jury dans Jury, celles qui exigent de consulter d’autres objets dans le service.
Signature des fichiers. SHA-256 et HMAC-SHA256 sont écrits dans le module (fichier empreinte.cpp), sans bibliothèque externe. Les résultats ont été comparés à ceux de la bibliothèque standard de Python sur cinq entrées, dont les vecteurs de test officiels de la RFC 4231.
Écriture atomique. Les fichiers sont écrits sous un nom .tmp, passés en lecture seule, puis renommés ; en cas d’échec les fichiers temporaires sont supprimés et les fichiers existants restent intacts.
Recherche par string_view. Les tables utilisent std::less<> comme comparateur, ce qui permet table.find(std::string_view) sans fabriquer de std::string à chaque recherche.
4.4 Difficultés rencontrées et solutions
Difficulté	Solution
Le socle utilise <print>, absent de GCC 13 : compilation impossible sur une installation ordinaire	Exiger GCC 14 ; l’indiquer dans la documentation
Le socle ne donne pas d’identifiant aux enseignants	Introduire un code ENS-nnn propre au module, sans modifier le socle
Tuteur hérite de Personne : le constructeur du socle lève sa propre exception avant que nos contrôles ne s’exécutent	Valider le nom et le prénom dans une fonction locale appelée dans la liste d’initialisation, avant la construction de la base
Le squelette utilisait des chaînes pour les dates et les matricules	Types Date, Heure et Matricule du socle, validés
Le squelette annonçait des méthodes sans les définir (erreur de liaison à la première utilisation)	Implémenter toutes les méthodes déclarées
Jury et Matricule n’ont pas de constructeur par défaut : impossible de renvoyer une valeur neutre dans un squelette	Lever std::logic_error dans les squelettes pour ces trois fonctions
Un fichier CSV modifié à la main contournait toutes les règles	Signatures HMAC vérifiées avant toute lecture
Rechargement : une erreur au milieu du fichier laissait des données à moitié chargées	Construire dans un service neuf et ne remplacer que si tout réussit
Les fichiers protégés en lecture seule empêchaient de réécrire	Écriture par fichier temporaire et renommage
Un test boucle indéfiniment tant qu’une fonction de service est vide	Documenter l’usage de ctest --timeout
4.5 Répartition du travail
La répartition officielle des fichiers entre les trois membres est la suivante.
Membre	Domaine	Fichiers
1	Services	gestion_stages.cpp, persistance_csv.cpp
2	Organismes et conventions	organisme.cpp, offre_stage.cpp, tuteur.cpp, convention_stage.cpp
3	Soutenances et planification	salle.cpp, soutenance.cpp, planificateur_soutenances.cpp
Les fichiers suivi/ (EtatStage, Stage, Jury), commun/ et app/ n’étaient attribués à aucun membre.
[À COMPLÉTER PAR L’ÉQUIPE : contribution réelle de chaque membre (qui a écrit, relu et testé quoi), avec les noms. Utiliser git shortlog -sn --all pour appuyer le tableau. Préciser aussi comment Git et GitHub ont été utilisés : branches (membre1/services, membre2/organismes, membre3/soutenances), règle de fusion dans main seulement si le code compile sans avertissement et si le test du domaine passe.]
5. Qualité
5.1 Stratégie de test
• Un exécutable de test par domaine, ce qui permet à chaque membre de tester sa partie : organismes (Membre 2), suivi des stages et jurys, soutenances (Membre 3), identifiants et persistance (Membre 1).
• Aucune bibliothèque de test externe : l’usage d’une telle bibliothèque n’était pas autorisé sans vérification. Un petit outil maison (Verificateur) affiche chaque vérification ([OK] ou [ÉCHEC]), vérifie qu’une exception d’un type précis est levée, et renvoie un code de sortie lu par CTest.
• Des cas valides et des cas d’erreur pour chaque règle : par exemple une transition autorisée et une interdite, un jury valide et un jury invalide, une salle libre et une salle occupée.
• Un aller-retour de persistance par fichier : on exporte, on recharge, on réexporte, et on vérifie que les fichiers sont identiques octet pour octet.
• Un jeu d’essai commun (jeuDeBase) fournit cinq enseignants, trois étudiants, un organisme, un tuteur, deux salles, deux conventions et deux stages.
• Les tests servent de spécification exécutable : le texte de chaque vérification décrit la règle attendue.
5.2 Résultats
Mesures relevées sur la version complète de référence du module, compilée en mode debug avec les sanitizers.
Exécutable	Domaine	Vérifications	Réussies
test_stages_organismes	Dates, organismes, offres, tuteurs, conventions, références	26	26
test_stages_suivi	États, transitions, stage, jury	32	32
test_stages_soutenances	Heures, chevauchements, conflits, disponibilités, salles	34	34
test_stages_identifiants	Génération et unicité des identifiants	18	18
test_stages_persistance	Hachage, aller-retour CSV, protection, fichiers incorrects, données de démonstration	45	45
Total		155	155

Vérification de bout en bout. Un scénario exécuté dans l’application a produit les messages attendus :
• transition interdite : « Transition interdite : « En cours » -> « Validé » » ;
• conflit de jury : « ENS-004 siège déjà le 2025-07-10 de 09:00 à 09:45 (soutenance SOUT-001) » ;
• fichier CSV modifié à la main : « Fichier(s) modifié(s) en dehors de l’application ou corrompu(s) : organismes.csv. Chargement refusé ».
Test du socle. Le socle n’a pas de test automatique. Nous l’avons contrôlé avec un scénario complet (promotion, deux UE, deux étudiants) dont les résultats concordent avec un calcul manuel : moyennes 14,33 et 7,95 pour des notes de 14,5 / 12 / 15 et 8 / 9 / 7, puis sauvegarde JSON, rechargement et export CSV.
5.3 Outils
Outil	Usage	Résultat
GCC 14.2, options -Wall -Wextra -Wpedantic -Wshadow -Wconversion	Compilation stricte	0 avertissement sur le socle et le module
AddressSanitizer et UBSan (preset debug)	Détecter erreurs mémoire et comportements indéfinis à l’exécution	Aucun problème détecté pendant les tests
CMake 3.25+, presets, Ninja	Construction et lancement des tests (CTest)	Fonctionne en debug et en release
clang-format (fichier .clang-format du dépôt)	Style de code uniforme	Appliqué aux fichiers du module
clang-tidy (fichier .clang-tidy du dépôt)	Analyse statique	Aucune erreur ; des remarques de style subsistent (noms courts, nombres littéraux)
Tests de mutation manuels	Vérifier que les tests savent échouer	Sept erreurs volontairement introduites (chevauchement, grade, transitions, identifiants, signature, lecture seule, salles libres), toutes détectées
Python (hashlib, hmac)	Contre-vérifier SHA-256 et HMAC	Résultats identiques
Mermaid	Diagramme de classes	Fichier diagramme-classes.mermaid
5.4 Couverture
La couverture de code n’a pas été mesurée avec un outil (par exemple gcov ou lcov). Nous ne donnons donc aucun pourcentage. À défaut, voici une couverture par règle métier : chacune des règles RG1 à RG17 de la section 2.3 est vérifiée par au moins un cas valide et un cas refusé, à l’exception des cas suivants qui ne sont pas testés : nombre très élevé d’enregistrements, écriture simultanée par deux processus, refus d’écriture réel sur un fichier en lecture seule avec un compte non administrateur (les tests ont tourné sous un compte administrateur et contrôlent les bits de permission).
5.5 Intégration continue
Aucune intégration continue n’est configurée dans le dépôt (pas de dossier .github/workflows). La vérification est manuelle : avant chaque fusion, chaque membre exécute cmake --build --preset debug (qui doit se terminer sans avertissement) puis ctest --preset debug --timeout 20. Une intégration continue minimale consisterait à lancer ces deux commandes dans un conteneur GCC 14 à chaque poussage ; elle fait partie des perspectives.
5.6 Revue croisée
Un audit du squelette fourni a été réalisé au début du projet : 17 problèmes ont été identifiés et corrigés (méthodes déclarées sans définition, hiérarchies d’erreurs séparées, chaînes à la place de types validés, etc.). Il est décrit dans docs/audit.md.
La revue croisée entre membres de l’équipe est la suivante.

6. Bilan
6.1 Écarts avec la conception et leurs raisons
La comparaison porte sur le squelette fourni au départ et sur la conception décrite dans docs/conception.md. [À COMPLÉTER PAR L’ÉQUIPE : confronter ce tableau à votre propre dossier de conception remis à l’enseignant et ajouter les écarts qui n’y figurent pas.]
Écart	Raison
Dates, heures et matricules : types validés (Date, Heure, Matricule) au lieu de chaînes de caractères	Garantir les invariants dès la construction et réutiliser le socle
Tuteur hérite de Personne au lieu de dupliquer nom et prénom	Ne pas dupliquer le socle ; illustrer l’héritage et la classe abstraite
Erreurs du module dérivées de uin::ErreurUIN et non de std::runtime_error	Une seule hiérarchie d’erreurs, un seul catch suffit
Code enseignant ENS-nnn introduit par le module	Le socle ne donne pas d’identifiant aux enseignants et ne devait pas être modifié
PersistanceCsv::exporter(source, dossier) et importer(cible, dossier)	Le squelette déclarait des méthodes sans accès aux données à sauvegarder
Salle devient une classe avec identifiant et nom ; Jury reçoit un identifiant	Demande de l’équipe : tous les éléments ont un identifiant généré automatiquement
Méthodes creer… ajoutées en plus des méthodes ajouter…	Générer les identifiants sans les demander à l’utilisateur ; les ajouter… servent au rechargement des fichiers
Consultation des salles : liste et salles libres sur un créneau	Demande de l’équipe après essai du programme
Signatures HMAC, lecture seule et écriture atomique des CSV	Demande de l’équipe : les données ne doivent être modifiées que par l’application
Les enseignants et les étudiants sont aussi écrits dans les CSV du module	Rechargement autonome du module ; au prix d’une duplication d’information avec le socle
Règles non précisées tranchées par des choix (voir RG3 à RG8, RG10 à RG12, RG15, RG16)	Le cahier des charges officiel n’était pas disponible lors de la conception ; à confirmer
Fonctionnalités avancées non réalisées ; pas d’intégration continue ; couverture non mesurée	Les fonctionnalités obligatoires étaient prioritaires ; manque de temps
6.2 Limites
• Les fonctionnalités avancées (notation pondérée, procès-verbaux, rappels, équilibrage de charge) ne sont pas réalisées.
• Les choix de règles listés en 2.3 (grade minimal du président, définition du conflit d’intérêts, transitions strictement linéaires, une convention par étudiant, une soutenance par stage) n’ont pas été confirmés par le cahier des charges officiel.
• Il n’est pas possible de modifier ou de supprimer un objet déjà créé (sauf l’adresse d’un organisme et la description d’une offre).
• Le module ne lit pas le fichier JSON du socle : les étudiants sont enregistrés par le menu ou via une promotion fournie à enregistrerPromotion.
• La protection des CSV est limitée : la clé de signature est dans le code ; Git ne conserve pas la lecture seule ; une ancienne version signée reste acceptée ; aucune défense contre l’injection de formules dans un tableur.
• Un identifiant libéré par l’annulation de la dernière soutenance peut être réattribué.
• Les planifications ne tiennent pas compte des jours fériés ni des horaires d’ouverture des salles.
• Non vérifié : compilation avec Clang ou MSVC, essai sous Parrot OS, ouverture des CSV dans Excel ou LibreOffice, refus d’écriture sur un fichier en lecture seule avec un compte non administrateur, couverture mesurée du code.
6.3 Perspectives
1.  Confirmer les règles choisies avec le cahier des charges officiel et ajuster le code et les tests.
2.  Ajouter la modification et la suppression d’objets, en vérifiant les références.
3.  Mettre en place une intégration continue (compilation, tests, sanitizers) et mesurer la couverture avec gcov ou lcov.
4.  Réaliser les fonctionnalités avancées : notation pondérée, procès-verbaux, rappels, équilibrage de la charge des encadrants (l’agenda par enseignant existe déjà).
5.  Lire directement le fichier JSON du socle pour éviter la duplication des étudiants.
6.  Conserver un compteur d’identifiants persistant pour ne jamais réattribuer un numéro.
7.  Proposer des créneaux libres automatiquement, et déplacer une soutenance.
6.4 Bilan de l’équipe
Le projet nous a fait pratiquer l’encapsulation avec invariants, l’héritage et la classe abstraite, la surcharge d’opérateurs, les exceptions et leurs garanties, la propriété sans pointeurs bruts, la généricité contrainte par un concept, CMake et la vérification par les tests, les sanitizers et l’analyse statique, ainsi que le travail à trois sur un même module.
[À COMPLÉTER PAR L’ÉQUIPE : bilan personnel de chaque membre (une à trois phrases chacun : ce qui a été appris, ce qui a été difficile).]
7. Annexes
Annexe A : demandes de modification du socle
Aucune modification du socle n’a été effectuée, et aucune demande de modification n’a été adressée à l’enseignant à ce jour.  Trois observations auraient pu donner lieu à une demande ; nous les avons contournées dans le module :
Observation	Contournement dans le module	Demande qui pourrait être faite
Enseignant n’a pas d’identifiant	Code ENS-nnn géré par GestionStages	Ajouter un identifiant (ou un matricule) à Enseignant
Le socle n’a pas de tests automatiques	Test manuel par scénario ; aucun test écrit par nous pour le socle	Fournir une cible CTest pour le socle
Le socle exige GCC 14 (<print>)	Documenter le prérequis	Indiquer le compilateur minimal dans la documentation du socle
Annexe B : déclaration d’usage d’outils d’assistance
Un assistant d’intelligence artificielle conversationnel (Claude, développé par Anthropic) a été utilisé pendant le projet. Voici ses usages, déclarés pour la transparence du travail.
Usage	Détail
Audit du squelette	Relevé de 17 problèmes (méthodes sans définition, types inadaptés, CMake, etc.)
Conception	Proposition de l’architecture en couches, des classes et des règles métier à partir de l’énoncé
Code	Rédaction d’une version de référence du module (domaine, services, persistance CSV, menu console) et des outils de hachage SHA-256 et HMAC
Tests	Rédaction des tests et de l’outil de test, tests de mutation, relevé des mesures de ce rapport
Documentation	README, document de conception, journal, rapport d’audit, répartition des tâches, diagramme de classes (Mermaid)
Préparation du travail d’équipe	Retrait des implémentations des neuf fichiers attribués pour que chaque membre les écrive lui-même, avec un plan d’implémentation
Communication	Aide à la préparation de la présentation et de ce rapport
L’assistant a compilé et exécuté le code dans son propre environnement (Linux, GCC 14.2) et a fourni les résultats. Il n’a eu accès ni au cahier des charges officiel, ni à l’historique Git du dépôt.
Les décisions (choix du périmètre, exigences ajoutées après essai du programme, répartition des tâches, validation) ont été prises par l’équipe.

Annexe D : compiler, lancer et tester
cmake --preset debug
cmake --build --preset debug
ctest --preset debug -V --timeout 20
./build/debug/modules/stages/uin-stages modules/stages/donnees/demo
Prérequis : GCC 14 ou plus, CMake 3.25 ou plus, accès à Internet à la première configuration (téléchargement de nlohmann/json par le socle). Dans l’application, le menu « Données » permet de charger le jeu de démonstration, de sauvegarder et de recharger les fichiers CSV.