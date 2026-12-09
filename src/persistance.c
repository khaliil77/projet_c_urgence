#include <stdio.h>
#include <stdlib.h>

#include "persistance.h"
#include "arbre.h"
#include "file_priorite.h"
#include "structures.h"

/* ---------------------------------------------------------------- */
/*  Sauvegarde binaire de l'etat du systeme                         */
/* ---------------------------------------------------------------- */

void sauvegarderDonnees(void) {
    FILE* f = fopen("urgences.dat", "wb");
    if (f == NULL) {
        printf("Erreur sauvegarde.\n");
        return;
    }

    FilePriorite* files[3] = {&fileCritique, &fileUrgent, &fileNormal};

    for (int i = 0; i < 3; i++) {
        int taille = files[i]->taille;
        fwrite(&taille, sizeof(int), 1, f);

        Noeud* c = files[i]->tete;
        while (c) {
            fwrite(&(c->patient), sizeof(Patient), 1, f);
            fwrite(&(c->dossier), sizeof(Dossier), 1, f);
            c = c->suivant;
        }
    }

    int nbTraites = 0;
    Noeud* c = listeTraites;
    while (c) {
        nbTraites++;
        c = c->suivant;
    }

    fwrite(&nbTraites, sizeof(int), 1, f);
    c = listeTraites;
    while (c) {
        fwrite(&(c->patient), sizeof(Patient), 1, f);
        fwrite(&(c->dossier), sizeof(Dossier), 1, f);
        c = c->suivant;
    }

    fclose(f);
}

/* ---------------------------------------------------------------- */
/*  Chargement de la sauvegarde                                     */
/* ---------------------------------------------------------------- */

void chargerDonnees(void) {
    FILE* f = fopen("urgences.dat", "rb");
    if (f == NULL) return;

    FilePriorite* files[3] = {&fileCritique, &fileUrgent, &fileNormal};

    for (int i = 0; i < 3; i++) {
        int taille;
        if (fread(&taille, sizeof(int), 1, f) != 1) {
            fclose(f);
            return;
        }

        for (int j = 0; j < taille; j++) {
            Patient p;
            Dossier d;
            fread(&p, sizeof(Patient), 1, f);
            fread(&d, sizeof(Dossier), 1, f);

            Noeud* n = (Noeud*)malloc(sizeof(Noeud));
            n->patient = p;
            n->dossier = d;
            n->suivant = NULL;
            enfiler(files[i], n);

            if (p.id >= prochainIdPatient) prochainIdPatient = p.id + 1;
            if (d.idDossier >= prochainIdDossier) prochainIdDossier = d.idDossier + 1;
        }
    }

    int nbTraites;
    if (fread(&nbTraites, sizeof(int), 1, f) != 1) {
        fclose(f);
        return;
    }

    for (int j = 0; j < nbTraites; j++) {
        Patient p;
        Dossier d;
        fread(&p, sizeof(Patient), 1, f);
        fread(&d, sizeof(Dossier), 1, f);

        Noeud* n = (Noeud*)malloc(sizeof(Noeud));
        n->patient = p;
        n->dossier = d;
        n->suivant = listeTraites;
        listeTraites = n;

        if (d.numChambre >= 0) {
            node_t* feuille = rechercher_feuille(racineHopital, p.nomDepartement);
            if (feuille && feuille->est_feuille) {
                Departement* dept = (Departement*)feuille->donnee;
                if (d.numChambre < dept->capacite)
                    dept->chambres[d.numChambre] = 1;
            }
        }
    }

    fclose(f);
}

/* ---------------------------------------------------------------- */
/*  Initialisation et liberation de la memoire                      */
/* ---------------------------------------------------------------- */

void libererMemoire(void) {
    FilePriorite* files[3] = {&fileCritique, &fileUrgent, &fileNormal};

    for (int i = 0; i < 3; i++)
        while (!estVide(files[i])) free(defiler(files[i]));

    Noeud* c = listeTraites;
    while (c) {
        Noeud* t = c;
        c = c->suivant;
        free(t);
    }

    liberer_arbre(racineHopital);
}

void initialiserSysteme(void) {
    initialiserFile(&fileCritique);
    initialiserFile(&fileUrgent);
    initialiserFile(&fileNormal);
    racineHopital = construire_arbre_departements();
}
