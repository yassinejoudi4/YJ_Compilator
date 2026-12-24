#ifndef PREDICTIONS_H
#define PREDICTIONS_H

#include "First_Follow.h"

// Initialiser les ensembles de prédictions
void initialiser_predictions(Ensemble predictions[], int nb_regles);

// Calculer les prédictions de toutes les règles
void calculer_predictions(
    Grammaire *g,
    Ensemble premier[],
    Ensemble suivant[],
    Ensemble predictions[]
);

#endif