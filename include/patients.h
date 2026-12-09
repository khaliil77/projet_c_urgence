#ifndef PATIENTS_H
#define PATIENTS_H

#include "structures.h"

/* ---------------------------------------------------------------- */
/*  Admissions, files d'attente et dossiers patients                */
/* ---------------------------------------------------------------- */

void ajouterPatient(void);
void afficherFileAttente(void);
void consulterDossiersTraites(void);
void afficherEtatDepartements(void);
void statistiques(void);
void affecterPatientEnAttente(node_t* feuille);

#endif /* PATIENTS_H */
