#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "patients.h"
#include "arbre.h"
#include "file_priorite.h"
#include "interface.h"
#include "couleurs.h"
#include "structures.h"

/* ---------------------------------------------------------------- */
/*  Affichage d'une file d'attente                                  */
/* ---------------------------------------------------------------- */

static void afficherUneFile(FilePriorite* f, const char* nomFile, const char* couleur) {
    printf("\n  %s%s%s — " BOLD "%d patient(s)" RESET "\n", couleur, nomFile, RESET, f->taille);
    if (estVide(f)) {
        printf("  " DIM "  (aucun patient en attente)" RESET "\n");
        return;
    }

    printf("  " DIM "┌──────┬─────────────────────┬──────────────────────┬────────────────────┐" RESET "\n");
    printf("  " DIM "│" RESET " " BOLD "#   " RESET " " DIM "│" RESET " " BOLD "Nom                 " RESET " " DIM "│" RESET
           " " BOLD "Motif                " RESET " " DIM "│" RESET " " BOLD "Departement         " RESET " " DIM "│" RESET "\n");
    printf("  " DIM "├──────┼─────────────────────┼──────────────────────┼────────────────────┤" RESET "\n");

    Noeud* c = f->tete;
    while (c) {
        printf("  " DIM "│" RESET " %-4d " DIM "│" RESET " %-19.19s " DIM "│" RESET " %-20.20s " DIM "│" RESET " %-18.18s " DIM "│" RESET "\n",
               c->dossier.idDossier,
               c->patient.nom,
               c->dossier.motif,
               c->patient.nomDepartement);
        c = c->suivant;
    }
    printf("  " DIM "└──────┴─────────────────────┴──────────────────────┴────────────────────┘" RESET "\n");
}

/* ---------------------------------------------------------------- */
/*  Affectation automatique des patients en attente                 */
/* ---------------------------------------------------------------- */

void affecterPatientEnAttente(node_t* feuille) {
    if (feuille == NULL || !feuille->est_feuille) return;
    Departement* d = (Departement*)feuille->donnee;
    if (lits_libres(feuille) == 0) return;

    FilePriorite* files[3] = {&fileCritique, &fileUrgent, &fileNormal};

    for (int i = 0; i < 3; i++) {
        Noeud* c = files[i]->tete;
        while (c) {
            if (strcmp(c->patient.nomDepartement, d->nom) == 0) {
                Noeud* suivantSauve = c->suivant;
                retirerDeFile(files[i], c);

                int numChambre = affecter_chambre(feuille);
                if (numChambre >= 0) {
                    c->dossier.numChambre = numChambre;
                    c->dossier.etat = 2;
                    c->suivant = listeTraites;
                    listeTraites = c;
                    printf("  " SUCCES " OK " RESET " Patient %s %s (Dossier #%d) affecte en %s chambre %d\n",
                           c->patient.nom, c->patient.prenom, c->dossier.idDossier,
                           d->nom, numChambre);
                } else {
                    enfiler(files[i], c);
                }
                c = suivantSauve;
            } else {
                c = c->suivant;
            }
        }
    }
}

/* ---------------------------------------------------------------- */
/*  Nouvelle admission                                              */
/* ---------------------------------------------------------------- */

void ajouterPatient(void) {
    effacerEcran();
    printf(BG_BLEU);
    afficherBanniere();
    printf("\n" BOLD BLANC "  NOUVELLE ADMISSION" RESET "\n");
    ligneHorizontale(70, CYAN);

    Noeud* nouveau = (Noeud*)malloc(sizeof(Noeud));
    if (nouveau == NULL) {
        printf(ROUGE "Erreur memoire.\n" RESET);
        pauseEcran();
        return;
    }

    nouveau->patient.id = prochainIdPatient++;
    lireChaine("\n  " BOLD "Nom" RESET " : ", nouveau->patient.nom, (int)sizeof(nouveau->patient.nom));
    lireChaine("  " BOLD "Prenom" RESET " : ", nouveau->patient.prenom, (int)sizeof(nouveau->patient.prenom));
    nouveau->patient.age = lireEntier("  " BOLD "Age" RESET " : ");

    nouveau->dossier.idDossier = prochainIdDossier++;
    nouveau->dossier.idPatient = nouveau->patient.id;
    lireChaine("  " BOLD "Motif" RESET " : ", nouveau->dossier.motif, (int)sizeof(nouveau->dossier.motif));
    nouveau->dossier.priorite = lireEntier("  " BOLD "Priorite" RESET " (1=Critique, 2=Urgent, 3=Normal) : ");
    while (nouveau->dossier.priorite < 1 || nouveau->dossier.priorite > 3)
        nouveau->dossier.priorite = lireEntier("  " ROUGE "Priorite invalide (1-3)" RESET " : ");

    nouveau->dossier.etat = 0;
    nouveau->dossier.numChambre = -1;
    nouveau->patient.nomDepartement[0] = '\0';

    node_t* feuilles[64];
    int nbFeuilles = 0;
    lister_feuilles(racineHopital, feuilles, &nbFeuilles);

    printf("\n" BOLD BLANC "  DEPARTEMENTS DISPONIBLES" RESET "\n");
    ligneHorizontale(70, CYAN);
    for (int i = 0; i < nbFeuilles; i++) {
        Departement* d = (Departement*)feuilles[i]->donnee;
        int libres = lits_libres(feuilles[i]);
        const char* coul = (libres == 0) ? ROUGE : (libres <= 2 ? JAUNE : VERT);
        printf("  " BOLD "%2d" RESET ". %-25s %s%2d libres / %2d" RESET "\n",
               i + 1, d->nom, coul, libres, d->capacite);
    }

    int choix;
    do {
        char prompt[64];
        snprintf(prompt, sizeof(prompt), "\n  " BOLD "Choisir un departement (1-%d)" RESET " : ", nbFeuilles);
        choix = lireEntier(prompt);
    } while (choix < 1 || choix > nbFeuilles);

    node_t* feuille = feuilles[choix - 1];
    Departement* d = (Departement*)feuille->donnee;
    strcpy(nouveau->patient.nomDepartement, d->nom);

    int numChambre = affecter_chambre(feuille);
    if (numChambre >= 0) {
        nouveau->dossier.numChambre = numChambre;
        nouveau->dossier.etat = 2;
        printf("\n  " SUCCES " OK " RESET " Chambre " BOLD "%d" RESET " affectee en " BOLD "%s" RESET ".\n",
               numChambre, d->nom);
        nouveau->suivant = listeTraites;
        listeTraites = nouveau;
    } else {
        printf("\n  " ALERTE " ATTENTION " RESET " %s est COMPLET. Patient mis en attente.\n", d->nom);
        if (nouveau->dossier.priorite == 1)      enfiler(&fileCritique, nouveau);
        else if (nouveau->dossier.priorite == 2) enfiler(&fileUrgent, nouveau);
        else                                     enfiler(&fileNormal, nouveau);
    }

    printf("  Dossier #%d enregistre (Patient : %s %s, Departement : %s).\n",
           nouveau->dossier.idDossier, nouveau->patient.nom, nouveau->patient.prenom, d->nom);
    printf("\n" RESET);
    pauseEcran();
}

/* ---------------------------------------------------------------- */
/*  Consultation des files d'attente                                */
/* ---------------------------------------------------------------- */

void afficherFileAttente(void) {
    effacerEcran();
    printf(BG_BLEU);
    afficherBanniere();
    printf("\n" BOLD BLANC "  FILES D'ATTENTE" RESET "\n");
    ligneHorizontale(70, CYAN);

    afficherUneFile(&fileCritique, "FILE CRITIQUE (Priorite 1)", ROUGE);
    afficherUneFile(&fileUrgent,   "FILE URGENTE  (Priorite 2)", JAUNE);
    afficherUneFile(&fileNormal,   "FILE NORMALE  (Priorite 3)", VERT);

    printf("\n" RESET);
    pauseEcran();
}

/* ---------------------------------------------------------------- */
/*  Patients hospitalises et liberation d'une chambre               */
/* ---------------------------------------------------------------- */

void consulterDossiersTraites(void) {
    effacerEcran();
    printf(BG_BLEU);
    afficherBanniere();
    printf("\n" BOLD BLANC "  PATIENTS DANS UNE CHAMBRE" RESET "\n");
    ligneHorizontale(70, CYAN);

    if (listeTraites == NULL) {
        printf("\n  " DIM "(aucun patient dans une chambre)" RESET "\n");
        printf("\n" RESET);
        pauseEcran();
        return;
    }

    printf("  " DIM "┌────┬──────┬─────────────────────┬──────────────────────┬────────────────────┬─────────┐" RESET "\n");
    printf("  " DIM "│" RESET " " BOLD "No " RESET " " DIM "│" RESET " " BOLD "#   " RESET " " DIM "│" RESET
           " " BOLD "Nom                 " RESET " " DIM "│" RESET " " BOLD "Motif                " RESET " " DIM "│" RESET
           " " BOLD "Departement         " RESET " " DIM "│" RESET " " BOLD "Chambre " RESET " " DIM "│" RESET "\n");
    printf("  " DIM "├────┼──────┼─────────────────────┼──────────────────────┼────────────────────┼─────────┤" RESET "\n");

    Noeud* c = listeTraites;
    int idx = 1;
    while (c) {
        printf("  " DIM "│" RESET " %-2d " DIM "│" RESET " %-4d " DIM "│" RESET " %-19.19s " DIM "│" RESET " %-20.20s " DIM "│" RESET
               " %-18.18s " DIM "│" RESET " %-7d " DIM "│" RESET "\n",
               idx++, c->dossier.idDossier,
               c->patient.nom, c->dossier.motif,
               c->patient.nomDepartement, c->dossier.numChambre);
        c = c->suivant;
    }
    printf("  " DIM "└────┴──────┴─────────────────────┴──────────────────────┴────────────────────┴─────────┘" RESET "\n");

    int choix = lireEntier("\n  Numero du dossier a liberer (0 = annuler) : ");
    if (choix <= 0) {
        printf(RESET);
        return;
    }

    Noeud* prev = NULL;
    c = listeTraites;
    int i = 1;
    while (c && i < choix) {
        prev = c;
        c = c->suivant;
        i++;
    }

    if (c == NULL) {
        printf("  " ROUGE "Dossier introuvable." RESET "\n" RESET);
        pauseEcran();
        return;
    }

    printf("\n  Patient : " BOLD "%s %s" RESET " — Chambre %d en %s\n",
           c->patient.nom, c->patient.prenom, c->dossier.numChambre, c->patient.nomDepartement);

    if (!confirmer("  Confirmer la liberation ?")) {
        printf("  " DIM "Annule." RESET "\n" RESET);
        pauseEcran();
        return;
    }

    node_t* feuille = rechercher_feuille(racineHopital, c->patient.nomDepartement);
    if (feuille && feuille->est_feuille) {
        int numCh = c->dossier.numChambre;
        if (liberer_chambre(feuille, numCh)) {
            printf("  " SUCCES " OK " RESET " Chambre %d en %s liberee.\n", numCh, c->patient.nomDepartement);

            if (prev == NULL) listeTraites = c->suivant;
            else prev->suivant = c->suivant;
            free(c);

            printf("\n  " CYAN "Recherche d'un patient en attente..." RESET "\n");
            affecterPatientEnAttente(feuille);
        } else {
            printf("  " ROUGE "Impossible de liberer (deja libre ?)." RESET "\n");
        }
    } else {
        printf("  " ROUGE "Departement introuvable." RESET "\n");
    }
    printf("\n" RESET);
    pauseEcran();
}

/* ---------------------------------------------------------------- */
/*  Etat des departements                                           */
/* ---------------------------------------------------------------- */

static void afficherEtatDepartementsRec(node_t* racine) {
    if (racine == NULL) return;

    afficherEtatDepartementsRec(racine->fils_gauche);
    if (racine->est_feuille) {
        Departement* d = (Departement*)racine->donnee;
        int libres = 0;
        for (int i = 0; i < d->capacite; i++)
            if (d->chambres[i] == 0) libres++;

        int occ = d->capacite - libres;
        const char* coul = VERT;
        if (occ == d->capacite) coul = ROUGE;
        else if (occ > d->capacite / 2) coul = JAUNE;

        printf("  %-25s  %s%2d/%-2d libres" RESET "      ", d->nom, coul, libres, d->capacite);
        printf("[");
        for (int i = 0; i < d->capacite; i++) {
            if (d->chambres[i] == 0) printf(VERT "□" RESET);
            else printf(ROUGE "■" RESET);
        }
        for (int i = d->capacite; i < 8; i++) printf(" ");
        printf("]\n");
    }
    afficherEtatDepartementsRec(racine->fils_droit);
}

void afficherEtatDepartements(void) {
    effacerEcran();
    printf(BG_BLEU);
    afficherBanniere();
    printf("\n" BOLD BLANC "  ETAT DES DEPARTEMENTS" RESET "\n");
    ligneHorizontale(70, CYAN);
    printf("  %-25s  %-18s  %s\n", BOLD "Departement" RESET, BOLD "Occupation" RESET, BOLD "Barre" RESET);
    printf("  " DIM "─────────────────────────────────────────────────────" RESET "\n");
    afficherEtatDepartementsRec(racineHopital);
    printf("\n  " DIM "Legende : " VERT "□ libre" RESET DIM "  " ROUGE "■ occupee" RESET "\n" RESET);
    pauseEcran();
}

/* ---------------------------------------------------------------- */
/*  Statistiques                                                    */
/* ---------------------------------------------------------------- */

void statistiques(void) {
    effacerEcran();
    printf(BG_BLEU);
    afficherBanniere();
    printf("\n" BOLD BLANC "  STATISTIQUES" RESET "\n");
    ligneHorizontale(60, CYAN);

    int totalAttente = fileCritique.taille + fileUrgent.taille + fileNormal.taille;
    int totalTraites = 0;
    Noeud* c = listeTraites;
    while (c) {
        totalTraites++;
        c = c->suivant;
    }

    printf("\n  " BOLD "Files d'attente :" RESET "\n");
    printf("    " ROUGE "Critique" RESET " : %2d\n", fileCritique.taille);
    printf("    " JAUNE "Urgente " RESET " : %2d\n", fileUrgent.taille);
    printf("    " VERT "Normale " RESET " : %2d\n", fileNormal.taille);
    printf("    " BOLD "Total    " RESET " : %2d\n", totalAttente);

    printf("\n  " BOLD "Patients dans une chambre :" RESET " " CYAN "%d" RESET "\n", totalTraites);

    int tot = lits_totaux(racineHopital);
    int occ = lits_occupes(racineHopital);
    if (tot > 0) {
        float pct = ((float)occ / tot) * 100;
        printf("\n  " BOLD "Occupation globale :" RESET "\n");
        printf("    %d/%d lits occupes (%.2f%%)\n", occ, tot, pct);
        int barre = (int)(pct / 2.5);
        printf("    [");
        for (int i = 0; i < 40; i++) {
            if (i < barre) {
                if (pct >= 80) printf(ROUGE "█" RESET);
                else if (pct >= 50) printf(JAUNE "█" RESET);
                else printf(VERT "█" RESET);
            } else {
                printf(DIM "░" RESET);
            }
        }
        printf("]\n");
    }
    printf("\n" RESET);
    pauseEcran();
}
