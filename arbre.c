#include <stdlib.h>
#include <string.h>

#include "arbre.h"

/* ---------------------------------------------------------------- */
/*  Construction de l'arbre                                         */
/* ---------------------------------------------------------------- */

node_t* creer_feuille(const char* nom, int capacite) {
    if (capacite > MAX_CHAMBRES) return NULL;

    node_t* feuille = (node_t*)malloc(sizeof(node_t));
    Departement* dept = (Departement*)malloc(sizeof(Departement));

    strcpy(dept->nom, nom);
    dept->capacite = capacite;
    for (int i = 0; i < MAX_CHAMBRES; i++) dept->chambres[i] = 0;

    feuille->donnee = dept;
    feuille->est_feuille = 1;
    feuille->fils_gauche = NULL;
    feuille->fils_droit = NULL;
    return feuille;
}

node_t* creer_noeud_interne(const char* nom) {
    node_t* noeud = (node_t*)malloc(sizeof(node_t));
    char* nom_copie = (char*)malloc(strlen(nom) + 1);

    strcpy(nom_copie, nom);
    noeud->donnee = nom_copie;
    noeud->est_feuille = 0;
    noeud->fils_gauche = NULL;
    noeud->fils_droit = NULL;
    return noeud;
}

node_t* construire_arbre_departements(void) {
    /* ---------------- Bloc A ---------------- */
    node_t* A_Ped_Med_Cardio    = creer_feuille("Cardio-Resp Ped", 5);
    node_t* A_Ped_Med_Gastro    = creer_feuille("Gastro-Neuro Ped", 4);
    node_t* A_Ped_Chir_Traumato = creer_feuille("Traumato-Ortho Ped", 6);
    node_t* A_Ped_Chir_Visc     = creer_feuille("Viscerale Ped", 3);

    node_t* A_Ped_Med = creer_noeud_interne("Medecine Ped");
    A_Ped_Med->fils_gauche = A_Ped_Med_Cardio;
    A_Ped_Med->fils_droit  = A_Ped_Med_Gastro;

    node_t* A_Ped_Chir = creer_noeud_interne("Chirurgie Ped");
    A_Ped_Chir->fils_gauche = A_Ped_Chir_Traumato;
    A_Ped_Chir->fils_droit  = A_Ped_Chir_Visc;

    node_t* A_Ped = creer_noeud_interne("Pediatrie A");
    A_Ped->fils_gauche = A_Ped_Med;
    A_Ped->fils_droit  = A_Ped_Chir;

    node_t* A_Ad_Med_Cardio    = creer_feuille("Cardio-Resp Ad", 5);
    node_t* A_Ad_Med_Gastro    = creer_feuille("Gastro-Neuro Ad", 4);
    node_t* A_Ad_Chir_Traumato = creer_feuille("Traumato-Ortho Ad", 6);
    node_t* A_Ad_Chir_Visc     = creer_feuille("Viscerale Ad", 3);

    node_t* A_Ad_Med = creer_noeud_interne("Medecine Ad");
    A_Ad_Med->fils_gauche = A_Ad_Med_Cardio;
    A_Ad_Med->fils_droit  = A_Ad_Med_Gastro;

    node_t* A_Ad_Chir = creer_noeud_interne("Chirurgie Ad");
    A_Ad_Chir->fils_gauche = A_Ad_Chir_Traumato;
    A_Ad_Chir->fils_droit  = A_Ad_Chir_Visc;

    node_t* A_Ad = creer_noeud_interne("Adulte A");
    A_Ad->fils_gauche = A_Ad_Med;
    A_Ad->fils_droit  = A_Ad_Chir;

    node_t* Bloc_A = creer_noeud_interne("Bloc A");
    Bloc_A->fils_gauche = A_Ped;
    Bloc_A->fils_droit  = A_Ad;

    /* ---------------- Bloc B ---------------- */
    node_t* B_Ped_Med_Cardio    = creer_feuille("Cardio-Resp Ped B", 5);
    node_t* B_Ped_Med_Gastro    = creer_feuille("Gastro-Neuro Ped B", 4);
    node_t* B_Ped_Chir_Traumato = creer_feuille("Traumato-Ortho Ped B", 6);
    node_t* B_Ped_Chir_Visc     = creer_feuille("Viscerale Ped B", 3);

    node_t* B_Ped_Med = creer_noeud_interne("Medecine Ped B");
    B_Ped_Med->fils_gauche = B_Ped_Med_Cardio;
    B_Ped_Med->fils_droit  = B_Ped_Med_Gastro;

    node_t* B_Ped_Chir = creer_noeud_interne("Chirurgie Ped B");
    B_Ped_Chir->fils_gauche = B_Ped_Chir_Traumato;
    B_Ped_Chir->fils_droit  = B_Ped_Chir_Visc;

    node_t* B_Ped = creer_noeud_interne("Pediatrie B");
    B_Ped->fils_gauche = B_Ped_Med;
    B_Ped->fils_droit  = B_Ped_Chir;

    node_t* B_Ad_Med_Cardio    = creer_feuille("Cardio-Resp Ad B", 5);
    node_t* B_Ad_Med_Gastro    = creer_feuille("Gastro-Neuro Ad B", 4);
    node_t* B_Ad_Chir_Traumato = creer_feuille("Traumato-Ortho Ad B", 6);
    node_t* B_Ad_Chir_Visc     = creer_feuille("Viscerale Ad B", 3);

    node_t* B_Ad_Med = creer_noeud_interne("Medecine Ad B");
    B_Ad_Med->fils_gauche = B_Ad_Med_Cardio;
    B_Ad_Med->fils_droit  = B_Ad_Med_Gastro;

    node_t* B_Ad_Chir = creer_noeud_interne("Chirurgie Ad B");
    B_Ad_Chir->fils_gauche = B_Ad_Chir_Traumato;
    B_Ad_Chir->fils_droit  = B_Ad_Chir_Visc;

    node_t* B_Ad = creer_noeud_interne("Adulte B");
    B_Ad->fils_gauche = B_Ad_Med;
    B_Ad->fils_droit  = B_Ad_Chir;

    node_t* Bloc_B = creer_noeud_interne("Bloc B");
    Bloc_B->fils_gauche = B_Ped;
    Bloc_B->fils_droit  = B_Ad;

    /* ---------------- Racine ---------------- */
    node_t* racine = creer_noeud_interne("Hopital");
    racine->fils_gauche = Bloc_A;
    racine->fils_droit  = Bloc_B;

    return racine;
}

/* ---------------------------------------------------------------- */
/*  Recherche et gestion des chambres                               */
/* ---------------------------------------------------------------- */

node_t* rechercher_feuille(node_t* racine, const char* nom) {
    if (racine == NULL) return NULL;
    if (racine->est_feuille) {
        Departement* d = (Departement*)racine->donnee;
        return (strcmp(d->nom, nom) == 0) ? racine : NULL;
    }

    node_t* res = rechercher_feuille(racine->fils_gauche, nom);
    if (res != NULL) return res;
    return rechercher_feuille(racine->fils_droit, nom);
}

int affecter_chambre(node_t* feuille) {
    if (feuille == NULL || !feuille->est_feuille) return -1;
    Departement* d = (Departement*)feuille->donnee;

    for (int i = 0; i < d->capacite; i++) {
        if (d->chambres[i] == 0) {
            d->chambres[i] = 1;
            return i;
        }
    }
    return -1;
}

int liberer_chambre(node_t* feuille, int numChambre) {
    if (feuille == NULL || !feuille->est_feuille) return 0;
    Departement* d = (Departement*)feuille->donnee;

    if (numChambre >= 0 && numChambre < d->capacite && d->chambres[numChambre] == 1) {
        d->chambres[numChambre] = 0;
        return 1;
    }
    return 0;
}

int lits_libres(node_t* feuille) {
    if (feuille == NULL || !feuille->est_feuille) return 0;
    Departement* d = (Departement*)feuille->donnee;

    int libres = 0;
    for (int i = 0; i < d->capacite; i++)
        if (d->chambres[i] == 0) libres++;
    return libres;
}

int lits_totaux(node_t* racine) {
    if (racine == NULL) return 0;
    if (racine->est_feuille) return ((Departement*)racine->donnee)->capacite;
    return lits_totaux(racine->fils_gauche) + lits_totaux(racine->fils_droit);
}

int lits_occupes(node_t* racine) {
    if (racine == NULL) return 0;
    if (racine->est_feuille) {
        Departement* d = (Departement*)racine->donnee;
        int occ = 0;
        for (int i = 0; i < d->capacite; i++)
            if (d->chambres[i] == 1) occ++;
        return occ;
    }
    return lits_occupes(racine->fils_gauche) + lits_occupes(racine->fils_droit);
}

/* ---------------------------------------------------------------- */
/*  Parcours et liberation                                          */
/* ---------------------------------------------------------------- */

void liberer_arbre(node_t* racine) {
    if (racine == NULL) return;
    liberer_arbre(racine->fils_gauche);
    liberer_arbre(racine->fils_droit);
    free(racine->donnee);
    free(racine);
}

void lister_feuilles(node_t* racine, node_t** tab, int* n) {
    if (racine == NULL) return;
    if (racine->est_feuille) {
        tab[*n] = racine;
        (*n)++;
        return;
    }
    lister_feuilles(racine->fils_gauche, tab, n);
    lister_feuilles(racine->fils_droit, tab, n);
}
