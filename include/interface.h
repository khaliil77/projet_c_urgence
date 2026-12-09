#ifndef INTERFACE_H
#define INTERFACE_H

/* ---------------------------------------------------------------- */
/*  Affichage, menus et saisie utilisateur                          */
/* ---------------------------------------------------------------- */

void effacerEcran(void);
void pauseEcran(void);
int confirmer(const char* question);

void ligneHorizontale(int largeur, const char* couleur);
void afficherBanniere(void);
void menuPrincipal(void);

int lireEntier(const char* prompt);
void lireChaine(const char* prompt, char* destination, int taille);

#endif /* INTERFACE_H */
