# Gestion des urgences hospitalières

Application console écrite en **langage C** pour gérer les admissions, les files d'attente
par priorité, l'affectation des chambres et le suivi de l'occupation des départements.

> **Périmètre :** outil de gestion administrative. Les niveaux de priorité sont saisis par
> le personnel. Le programme ne réalise aucun diagnostic et ne prend aucune décision médicale.

## 1. Fonctionnalités

- Enregistrer une arrivée et créer un dossier.
- Affecter un niveau de priorité (1 critique, 2 urgent, 3 normal).
- Afficher les files d'attente séparées par priorité.
- Affecter une chambre lorsqu'une place est disponible.
- Consulter les patients actuellement en chambre et libérer une chambre.
- Afficher l'état des départements et le plan de l'hôpital.
- Consulter des statistiques d'attente et d'occupation.
- Sauvegarder et recharger les données.

**Précision sur le suivi :** dans cette version, l'écran qui était nommé « dossiers traités »
présente en réalité les patients actuellement affectés à une chambre. La libération d'une
chambre retire ce patient de cette liste. Il ne s'agit donc pas encore d'un historique permanent
des séjours terminés.

## 2. Organisation du dépôt

```text
GestionUrgencesModulaire/
├── data/
│   └── jeu_test.csv          # Jeu de données de démonstration
├── include/
│   ├── structures.h          # Structures et variables partagées
│   ├── colors.h              # Codes couleur du terminal
│   ├── common.h              # En-tête commun
│   ├── queue.h               # Interface des files de priorité
│   ├── hospital.h            # Interface de l'arbre et des chambres
│   ├── ui.h                  # Interface d'affichage et de saisie
│   ├── admissions.h          # Interface des admissions
│   ├── statistics.h          # Interface des statistiques
│   └── persistence.h         # Interface de sauvegarde/chargement
├── src/
│   ├── main.c                # Point d'entrée et menu principal
│   ├── state.c               # Définition des variables globales
│   ├── queue.c               # Opérations FIFO
│   ├── hospital.c            # Arbre des départements et chambres
│   ├── ui.c                  # Menus, saisie et affichage
│   ├── admissions.c          # Admissions et gestion des patients en chambre
│   ├── statistics.c          # Calcul des statistiques
│   └── persistence.c         # Chargement CSV et sauvegarde binaire
├── .gitignore
├── Makefile
└── README.md
```

## 3. Structures de données

- `Patient` : identifiant, nom, prénom, âge et département demandé.
- `Dossier` : identifiants, motif, priorité, état et numéro de chambre.
- `Noeud` : élément de liste chaînée associant un patient à son dossier.
- `FilePriorite` : file FIFO ; une file distincte est utilisée pour chaque niveau de priorité.
- `Departement` : capacité et état d'occupation des chambres.
- `node_t` : arbre binaire représentant les blocs et départements de l'hôpital.

## 4. Compilation et exécution

### Avec GCC (Linux / macOS)

Depuis la racine du dépôt :

```bash
make
./gestion_urgences
```

Ou directement :

```bash
gcc -std=c11 -Wall -Wextra -Iinclude src/*.c -o gestion_urgences
./gestion_urgences
```

### Avec MinGW (Windows)

Dans PowerShell ou le terminal MinGW :

```powershell
gcc -std=c11 -Wall -Wextra -Iinclude src/*.c -o gestion_urgences.exe
.\gestion_urgences.exe
```

Un terminal prenant en charge les séquences ANSI est recommandé pour les couleurs.

## 5. Jeu de données de test

Le fichier `data/jeu_test.csv` contient **8 dossiers fictifs** :
- 3 patients déjà affectés à une chambre ;
- 2 patients en attente de priorité critique ;
- 1 patient en attente de priorité urgente ;
- 2 patients en attente de priorité normale.

Au premier lancement, si le fichier `urgences.dat` n'existe pas dans le répertoire courant,
l'application charge automatiquement `data/jeu_test.csv`.

Le CSV utilise le séparateur point-virgule et les colonnes suivantes :

```text
idPatient;idDossier;nom;prenom;age;motif;priorite;etat;departement;chambre
```

Valeurs d'état :
- `0` : patient en attente ;
- `2` : patient affecté à une chambre.

Les noms de départements du CSV doivent correspondre exactement à ceux définis dans
`src/hospital.c`.

### Revenir au jeu de test initial

La sauvegarde de travail est créée dans `urgences.dat`. Pour recharger le jeu de démonstration
depuis le début, fermer l'application puis supprimer ce fichier :

```bash
rm -f urgences.dat
```

Sous Windows :

```powershell
Remove-Item urgences.dat
```

Au prochain lancement, le CSV sera chargé de nouveau.

## 6. Sauvegarde

Le programme sauvegarde les files d'attente et les patients actuellement en chambre dans
`urgences.dat`, à l'aide d'un format binaire C. Ce fichier est généré localement et ignoré par Git.
Le format binaire est destiné à être utilisé avec une compilation compatible du programme.

## 7. Dépôt GitHub et remise sur Google Classroom

Après avoir décompressé le projet, ouvrir un terminal à la racine du dossier :

```bash
git init
git add .
git commit -m "Initial commit - gestion des urgences"
git branch -M main
```

Créer ensuite un dépôt vide sur GitHub (sans générer de README supplémentaire), puis relier
le dépôt local au dépôt distant :

```bash
git remote add origin https://github.com/VOTRE-NOM/GestionUrgencesModulaire.git
git push -u origin main
```

Remplacer `VOTRE-NOM` par votre identifiant GitHub et adapter l'URL au dépôt réellement créé.
Enfin, copier l'URL du dépôt GitHub et la déposer dans le devoir correspondant sur Google Classroom.

## 8. Limites connues

- Projet pédagogique en mode console, non destiné à une utilisation clinique réelle.
- Le niveau de priorité est fourni par le personnel ; aucune évaluation médicale n'est automatisée.
- La version actuelle suit les patients en attente ou en chambre, mais ne conserve pas encore
  un historique permanent des séjours terminés.
