
#ifndef FIRST_FOLLOW_H
#define FIRST_FOLLOW_H

#include "structures.h"

// Initialiser les ensembles PREMIER
void initialiser_premier(Ensemble premier[], int nb_non_terminaux);
void initialiser_suivant(Ensemble suivant[], int nb_non_terminaux);

// Calculer PREMIER d'une production
void calculer_premier_production(
    Grammaire *g,
    Ensemble premier[],
    char *production,
    Ensemble *resultat
);

// Calculer PREMIER de chaque non-terminal
void calculer_premier(Grammaire *g, Ensemble premier[]);

int indice_non_terminal(Grammaire *g, char symbole);

// calculer suivant 
void calculer_suivant(Grammaire *g, Ensemble premier[], Ensemble suivant[]);

void calculer_prediction(
    Grammaire *g,
    Ensemble premier[],
    Ensemble suivant[],
    Regle *r,
    Ensemble *resultat
);
#endif
