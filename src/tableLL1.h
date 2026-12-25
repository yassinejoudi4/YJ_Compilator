#ifndef TABLELL1_H
#define TABLELL1_H

#include "predictions.h"

// Initialiser la table LL(1)
void initialiser_table(TableLL1 *table, Grammaire *g);

// Construire la table LL(1)
int construire_table(
    TableLL1 *table,
    Grammaire *g,
    Ensemble predictions[]
);

// Afficher la table LL(1)
void afficher_table(TableLL1 *table);

#endif