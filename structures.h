#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <stddef.h>

#define MAX_CHAMBRES 8

/* ---------------------------------------------------------------- */
/*  Structures de donnees du systeme                                */
/* ---------------------------------------------------------------- */

typedef struct {
    int id;
    char nom[50];
    char prenom[50];
    int age;
    char nomDepartement[50];
} Patient;

typedef struct {
    int idDossier;
    int idPatient;
    char motif[100];
    int priorite;      /* 1 = critique, 2 = urgent, 3 = normal */
    int etat;          /* 0 = en attente, 2 = hospitalise      */
    int numChambre;
} Dossier;

typedef struct Noeud {
    Patient patient;
    Dossier dossier;
    struct Noeud* suivant;
} Noeud;

typedef struct {
    char nom[50];
    int chambres[MAX_CHAMBRES]; /* 0 = libre, 1 = occupee */
    int capacite;
} Departement;

typedef struct node {
    void* donnee;               /* Departement* (feuille) ou char* (noeud interne) */
    int est_feuille;
    struct node* fils_gauche;
    struct node* fils_droit;
} node_t;

typedef struct {
    Noeud* tete;
    Noeud* queue;
    int taille;
} FilePriorite;

/* ---------------------------------------------------------------- */
/*  Etat global partage (defini dans src/etat.c)                    */
/* ---------------------------------------------------------------- */

extern FilePriorite fileCritique;
extern FilePriorite fileUrgent;
extern FilePriorite fileNormal;

extern Noeud* listeTraites;      /* patients actuellement hospitalises */
extern node_t* racineHopital;    /* arbre des departements             */

extern int prochainIdPatient;
extern int prochainIdDossier;

#endif /* STRUCTURES_H */
