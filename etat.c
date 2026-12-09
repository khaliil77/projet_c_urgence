#include "structures.h"

/* ---------------------------------------------------------------- */
/*  Definitions des variables globales partagees                    */
/* ---------------------------------------------------------------- */

FilePriorite fileCritique;
FilePriorite fileUrgent;
FilePriorite fileNormal;

Noeud* listeTraites = NULL;
node_t* racineHopital = NULL;

int prochainIdPatient = 1;
int prochainIdDossier = 1000;
