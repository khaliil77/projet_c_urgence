#include <stdio.h>

#ifdef _WIN32
    #include <windows.h>
#endif

#include "interface.h"
#include "patients.h"
#include "plan.h"
#include "persistance.h"
#include "couleurs.h"

/* ---------------------------------------------------------------- */
/*  Point d'entree de l'application                                 */
/* ---------------------------------------------------------------- */

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    GetConsoleMode(h, &mode);
    SetConsoleMode(h, mode | 0x0004);
#endif

    initialiserSysteme();
    chargerDonnees();

    int choix;
    do {
        menuPrincipal();
        choix = lireEntier("  " BOLD BLANC "Votre choix" RESET " ▸ ");

        switch (choix) {
            case 1:
                ajouterPatient();
                break;
            case 2:
                afficherFileAttente();
                break;
            case 3:
                consulterDossiersTraites();
                break;
            case 4:
                afficherEtatDepartements();
                break;
            case 5:
                afficherPlanHopital();
                break;
            case 6:
                afficherPlanHopitalCompacte();
                break;
            case 7:
                statistiques();
                break;
            case 8:
                effacerEcran();
                printf(BG_BLEU);
                afficherBanniere();
                printf("\n  " CYAN "Sauvegarde en cours..." RESET "\n");
                sauvegarderDonnees();
                printf("  " SUCCES " OK " RESET " Donnees sauvegardees dans urgences.dat\n");
                printf("\n" RESET);
                pauseEcran();
                break;
            case 0:
                effacerEcran();
                printf(BG_BLEU);
                afficherBanniere();
                printf("\n  " JAUNE "Sauvegarde et fermeture..." RESET "\n");
                sauvegarderDonnees();
                libererMemoire();
                printf("  " SUCCES " OK " RESET " A bientot !\n\n");
                printf(RESET);
                break;
            default:
                printf("  " ROUGE "Choix invalide." RESET "\n");
                pauseEcran();
        }
    } while (choix != 0);

    printf(RESET);
    return 0;
}
