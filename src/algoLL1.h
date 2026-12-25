#ifndef ALGOLL1_H
#define ALGOLL1_H

#include "predictions.h"

// Vérifier si une grammaire est LL(1)
int verifier_LL1(Grammaire *g, Ensemble predictions[]);

#endif