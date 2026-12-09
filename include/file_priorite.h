#ifndef FILE_PRIORITE_H
#define FILE_PRIORITE_H

#include "structures.h"

/* ---------------------------------------------------------------- */
/*  File FIFO chainee utilisee pour les patients en attente         */
/* ---------------------------------------------------------------- */

void initialiserFile(FilePriorite* f);
void enfiler(FilePriorite* f, Noeud* n);
Noeud* defiler(FilePriorite* f);
int estVide(FilePriorite* f);
void retirerDeFile(FilePriorite* f, Noeud* cible);

#endif /* FILE_PRIORITE_H */
