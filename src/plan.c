#include <stdio.h>
#include <string.h>

#include "plan.h"
#include "arbre.h"
#include "interface.h"
#include "couleurs.h"
#include "structures.h"

/* ---------------------------------------------------------------- */
/*  Recherche du patient occupe une chambre donnee                  */
/* ---------------------------------------------------------------- */

static Noeud* trouver_patient_par_chambre(node_t* feuille, int numChambre) {
    if (feuille == NULL || !feuille->est_feuille) return NULL;
    Departement* d = (Departement*)feuille->donnee;

    Noeud* c = listeTraites;
    while (c) {
        if (strcmp(c->patient.nomDepartement, d->nom) == 0 &&
            c->dossier.numChambre == numChambre)
            return c;
        c = c->suivant;
    }
    return NULL;
}

/* ---------------------------------------------------------------- */
/*  Arborescence detaillee : departements et chambres               */
/* ---------------------------------------------------------------- */

static void afficher_arborescence_color(node_t* racine, const char* prefixe, int estDernier) {
    if (racine == NULL) return;

    printf("%s" DIM "%s" RESET, prefixe, estDernier ? "└── " : "├── ");
    if (!racine->est_feuille) {
        printf(CYAN "[+] %s" RESET "\n", (char*)racine->donnee);
    } else {
        Departement* d = (Departement*)racine->donnee;
        int libres = 0;
        for (int i = 0; i < d->capacite; i++)
            if (d->chambres[i] == 0) libres++;

        int occ = d->capacite - libres;
        const char* coul = VERT;
        if (occ == d->capacite) coul = ROUGE;
        else if (occ > 0) coul = JAUNE;

        printf(MAGENTA "[D]" RESET " " BOLD "%-25s" RESET "  %s(%d/%d libres)" RESET "\n",
               d->nom, coul, libres, d->capacite);
    }

    char nouveauPrefixe[512];
    snprintf(nouveauPrefixe, sizeof(nouveauPrefixe), "%s%s",
             prefixe, estDernier ? "    " : "│   ");

    if (!racine->est_feuille) {
        afficher_arborescence_color(racine->fils_gauche, nouveauPrefixe, racine->fils_droit == NULL);
        afficher_arborescence_color(racine->fils_droit,  nouveauPrefixe, 1);
    } else {
        Departement* d = (Departement*)racine->donnee;
        for (int i = 0; i < d->capacite; i++) {
            int dernier = (i == d->capacite - 1);
            printf("%s" DIM "%s" RESET, nouveauPrefixe, dernier ? "└── " : "├── ");
            if (d->chambres[i] == 0) {
                printf(DIM "Chambre %d : " VERT "[LIBRE]" RESET "\n", i);
            } else {
                Noeud* p = trouver_patient_par_chambre(racine, i);
                if (p) printf("Chambre %d : " BOLD "%s %s" RESET " " DIM "(Dossier #%d)" RESET "\n",
                              i, p->patient.nom, p->patient.prenom, p->dossier.idDossier);
                else   printf("Chambre %d : " ROUGE "[OCCUPEE - introuvable]" RESET "\n", i);
            }
        }
    }
}

/* ---------------------------------------------------------------- */
/*  Arborescence compacte : uniquement les patients hospitalises    */
/* ---------------------------------------------------------------- */

static void afficher_arborescence_compacte(node_t* racine, const char* prefixe, int estDernier) {
    if (racine == NULL) return;

    printf("%s" DIM "%s" RESET, prefixe, estDernier ? "└── " : "├── ");
    if (!racine->est_feuille) {
        printf(CYAN "[+] %s" RESET "\n", (char*)racine->donnee);
    } else {
        Departement* d = (Departement*)racine->donnee;
        int libres = 0;
        for (int i = 0; i < d->capacite; i++)
            if (d->chambres[i] == 0) libres++;

        int occ = d->capacite - libres;
        const char* coul = VERT;
        if (occ == d->capacite) coul = ROUGE;
        else if (occ > 0) coul = JAUNE;

        printf(MAGENTA "[D]" RESET " " BOLD "%-25s" RESET "  %s(%d/%d libres)" RESET "\n",
               d->nom, coul, libres, d->capacite);
    }

    char nouveauPrefixe[512];
    snprintf(nouveauPrefixe, sizeof(nouveauPrefixe), "%s%s",
             prefixe, estDernier ? "    " : "│   ");

    if (!racine->est_feuille) {
        afficher_arborescence_compacte(racine->fils_gauche, nouveauPrefixe, racine->fils_droit == NULL);
        afficher_arborescence_compacte(racine->fils_droit,  nouveauPrefixe, 1);
    } else {
        Departement* d = (Departement*)racine->donnee;
        int auMoinsUn = 0;
        for (int i = 0; i < d->capacite; i++) {
            if (d->chambres[i] == 1) {
                Noeud* p = trouver_patient_par_chambre(racine, i);
                printf("%s" DIM "├── " RESET, nouveauPrefixe);
                if (p) printf("Chambre %d : " BOLD "%s %s" RESET "\n", i, p->patient.nom, p->patient.prenom);
                else   printf("Chambre %d : " ROUGE "[OCCUPEE - introuvable]" RESET "\n", i);
                auMoinsUn = 1;
            }
        }
        if (!auMoinsUn) printf("%s" DIM "└── (aucun patient)" RESET "\n", nouveauPrefixe);
    }
}

/* ---------------------------------------------------------------- */
/*  Ecrans publics                                                  */
/* ---------------------------------------------------------------- */

void afficherPlanHopital(void) {
    effacerEcran();
    printf(BG_BLEU);
    afficherBanniere();
    printf("\n" BOLD BLANC "  PLAN DE L'HOPITAL (detaille)" RESET "\n");
    ligneHorizontale(70, CYAN);
    if (racineHopital == NULL) {
        printf("(arbre vide)\n");
        pauseEcran();
        return;
    }
    printf("\n" CYAN "[+] %s" RESET "\n", (char*)racineHopital->donnee);
    afficher_arborescence_color(racineHopital->fils_gauche, "", 0);
    afficher_arborescence_color(racineHopital->fils_droit,  "", 1);
    printf("\n" RESET);
    pauseEcran();
}

void afficherPlanHopitalCompacte(void) {
    effacerEcran();
    printf(BG_BLEU);
    afficherBanniere();
    printf("\n" BOLD BLANC "  PLAN DE L'HOPITAL (compact)" RESET "\n");
    ligneHorizontale(70, CYAN);
    if (racineHopital == NULL) {
        printf("(arbre vide)\n");
        pauseEcran();
        return;
    }
    printf("\n" CYAN "[+] %s" RESET "\n", (char*)racineHopital->donnee);
    afficher_arborescence_compacte(racineHopital->fils_gauche, "", 0);
    afficher_arborescence_compacte(racineHopital->fils_droit,  "", 1);
    printf("\n" RESET);
    pauseEcran();
}
