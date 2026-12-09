#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "interface.h"
#include "couleurs.h"
#include "arbre.h"
#include "structures.h"

/* ---------------------------------------------------------------- */
/*  Outils d'affichage                                              */
/* ---------------------------------------------------------------- */

void effacerEcran(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pauseEcran(void) {
    printf("\n" DIM "Appuyez sur Entree pour continuer..." RESET);
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

static void centre(const char* texte, int largeur, const char* couleur) {
    int len = (int)strlen(texte);
    int espaces = (largeur - len) / 2;

    printf("%s", couleur);
    for (int i = 0; i < espaces; i++) printf(" ");
    printf("%s", texte);
    for (int i = 0; i < largeur - len - espaces; i++) printf(" ");
    printf(RESET);
}

void ligneHorizontale(int largeur, const char* couleur) {
    printf("%s", couleur);
    for (int i = 0; i < largeur; i++) printf("─");
    printf(RESET "\n");
}

/* ---------------------------------------------------------------- */
/*  Saisie utilisateur                                              */
/* ---------------------------------------------------------------- */

int confirmer(const char* question) {
    char rep[10];
    printf("%s " JAUNE "[O/n]" RESET " : ", question);
    if (fgets(rep, sizeof(rep), stdin) == NULL) return 0;
    return (rep[0] == 'o' || rep[0] == 'O' || rep[0] == '\n');
}

int lireEntier(const char* prompt) {
    char ligne[64];
    int v;

    while (1) {
        printf("%s", prompt);
        if (fgets(ligne, sizeof(ligne), stdin) == NULL) return -1;
        if (sscanf(ligne, "%d", &v) == 1) return v;
        printf("  " ROUGE "Entree invalide. Reessayez." RESET "\n");
    }
}

void lireChaine(const char* prompt, char* destination, int taille) {
    printf("%s", prompt);
    if (fgets(destination, taille, stdin) == NULL) {
        destination[0] = '\0';
        return;
    }
    destination[strcspn(destination, "\n")] = '\0';
}

/* ---------------------------------------------------------------- */
/*  Banniere et menu principal                                      */
/* ---------------------------------------------------------------- */

void afficherBanniere(void) {
    int tot = lits_totaux(racineHopital);
    int occ = lits_occupes(racineHopital);
    int libres = tot - occ;
    int attente = fileCritique.taille + fileUrgent.taille + fileNormal.taille;

    printf("\n");
    printf(TITRE "╔══════════════════════════════════════════════════════════════════╗" RESET "\n");
    printf(TITRE "║" RESET);
    centre("GESTION DES URGENCES HOSPITALIERES", 66, TITRE);
    printf(TITRE "║" RESET "\n");
    printf(TITRE "╠══════════════════════════════════════════════════════════════════╣" RESET "\n");
    printf(TITRE "║" RESET);
    printf(TEXTE_SUR_BLEU "  Lits libres : " RESET VERT "%2d" RESET
           TEXTE_SUR_BLEU "   Occupes : " RESET ROUGE "%2d" RESET
           TEXTE_SUR_BLEU "   En attente : " RESET JAUNE "%2d" RESET
           TEXTE_SUR_BLEU "   Total : " RESET CYAN "%2d" RESET "     ",
           libres, occ, attente, tot);
    printf(TITRE "║" RESET "\n");
    printf(TITRE "╚══════════════════════════════════════════════════════════════════╝" RESET "\n");
}

void menuPrincipal(void) {
    effacerEcran();
    printf(BG_BLEU);
    afficherBanniere();

    printf("\n");
    printf(BG_BLEU "  ┌─ " TITRE_ACCENT "ADMISSION" RESET BG_BLEU " ─────────────────────────────────────────┐" RESET "\n");
    printf(BG_BLEU "  │" RESET BG_BLEU "  " RESET BOLD BLANC "[1]" RESET BG_BLEU "  Enregistrer une arrivee                         │" RESET "\n");
    printf(BG_BLEU "  │" RESET BG_BLEU "  " RESET BOLD BLANC "[2]" RESET BG_BLEU "  Afficher les files d'attente                    │" RESET "\n");
    printf(BG_BLEU "  └──────────────────────────────────────────────────────┘" RESET "\n");

    printf("\n");
    printf(BG_BLEU "  ┌─ " TITRE_ACCENT "GESTION DES LITS" RESET BG_BLEU " ───────────────────────────────────┐" RESET "\n");
    printf(BG_BLEU "  │" RESET BG_BLEU "  " RESET BOLD BLANC "[3]" RESET BG_BLEU "  Consulter dossiers traites / liberer chambre    │" RESET "\n");
    printf(BG_BLEU "  │" RESET BG_BLEU "  " RESET BOLD BLANC "[4]" RESET BG_BLEU "  Etat resume des departements                    │" RESET "\n");
    printf(BG_BLEU "  └──────────────────────────────────────────────────────┘" RESET "\n");

    printf("\n");
    printf(BG_BLEU "  ┌─ " TITRE_ACCENT "VISUALISATION" RESET BG_BLEU " ──────────────────────────────────────┐" RESET "\n");
    printf(BG_BLEU "  │" RESET BG_BLEU "  " RESET BOLD BLANC "[5]" RESET BG_BLEU "  Plan de l'hopital (arborescence detaillee)      │" RESET "\n");
    printf(BG_BLEU "  │" RESET BG_BLEU "  " RESET BOLD BLANC "[6]" RESET BG_BLEU "  Plan de l'hopital (arborescence compacte)       │" RESET "\n");
    printf(BG_BLEU "  │" RESET BG_BLEU "  " RESET BOLD BLANC "[7]" RESET BG_BLEU "  Statistiques                                    │" RESET "\n");
    printf(BG_BLEU "  └──────────────────────────────────────────────────────┘" RESET "\n");

    printf("\n");
    printf(BG_BLEU "  ┌─ " TITRE_ACCENT "SYSTEME" RESET BG_BLEU " ───────────────────────────────────────────┐" RESET "\n");
    printf(BG_BLEU "  │" RESET BG_BLEU "  " RESET BOLD BLANC "[8]" RESET BG_BLEU "  Sauvegarder                                     │" RESET "\n");
    printf(BG_BLEU "  │" RESET BG_BLEU "  " RESET BOLD BLANC "[0]" RESET BG_BLEU "  Quitter                                         │" RESET "\n");
    printf(BG_BLEU "  └──────────────────────────────────────────────────────┘" RESET "\n");
    printf("\n" RESET);
}
