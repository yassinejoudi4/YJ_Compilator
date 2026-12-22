
#ifndef STRUCTURES_H
#define STRUCTURES_H

#define MAX_NON_TERMINAUX 94
#define MAX_TERMINAUX 95
#define MAX_REGLES 50
#define MAX_PRODUCTION 256

// Représentation d'une règle A -> production
typedef struct {
    char gauche;
    char droite[MAX_PRODUCTION];
    int longueur;
} Regle;

// Ensemble de règles de la grammaire
typedef struct {
    Regle regles[MAX_REGLES];
    int nb_regles;
} Grammaire;

// Ensemble de symboles
typedef struct {
    char symboles[MAX_TERMINAUX];
    int taille;
    int contient_epsilon;
} Ensemble;

// Table d'analyse LL(1)
typedef struct {
    char non_terminaux[MAX_NON_TERMINAUX];
    char terminaux[MAX_TERMINAUX];
    char cases[MAX_NON_TERMINAUX][MAX_TERMINAUX][MAX_PRODUCTION];

    int nb_non_terminaux;
    int nb_terminaux;
} TableLL1;

#endif
