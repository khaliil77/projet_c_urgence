#ifndef ARBRE_H
#define ARBRE_H

#include "structures.h"

/* ---------------------------------------------------------------- */
/*  Arbre binaire des departements et gestion des lits              */
/* ---------------------------------------------------------------- */

node_t* creer_feuille(const char* nom, int capacite);
node_t* creer_noeud_interne(const char* nom);
node_t* construire_arbre_departements(void);
node_t* rechercher_feuille(node_t* racine, const char* nom);

int affecter_chambre(node_t* feuille);
int liberer_chambre(node_t* feuille, int numChambre);
int lits_libres(node_t* feuille);
int lits_totaux(node_t* racine);
int lits_occupes(node_t* racine);

void liberer_arbre(node_t* racine);
void lister_feuilles(node_t* racine, node_t** tab, int* n);

#endif /* ARBRE_H */
