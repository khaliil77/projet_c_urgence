#include "file_priorite.h"

/* ---------------------------------------------------------------- */
/*  File FIFO chainee                                               */
/* ---------------------------------------------------------------- */

void initialiserFile(FilePriorite* f) {
    f->tete = NULL;
    f->queue = NULL;
    f->taille = 0;
}

int estVide(FilePriorite* f) {
    return f->tete == NULL;
}

void enfiler(FilePriorite* f, Noeud* n) {
    n->suivant = NULL;
    if (estVide(f)) {
        f->tete = n;
        f->queue = n;
    } else {
        f->queue->suivant = n;
        f->queue = n;
    }
    f->taille++;
}

Noeud* defiler(FilePriorite* f) {
    if (estVide(f)) return NULL;

    Noeud* n = f->tete;
    f->tete = f->tete->suivant;
    if (f->tete == NULL) f->queue = NULL;
    f->taille--;
    return n;
}

void retirerDeFile(FilePriorite* f, Noeud* cible) {
    Noeud* prev = NULL;
    Noeud* c = f->tete;

    while (c) {
        if (c == cible) {
            if (prev == NULL) f->tete = c->suivant;
            else prev->suivant = c->suivant;

            if (c == f->queue) f->queue = prev;
            f->taille--;
            c->suivant = NULL;
            return;
        }
        prev = c;
        c = c->suivant;
    }
}
