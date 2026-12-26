#ifndef STRUCTURES_H
#define STRUCTURES_H

#define MAX_NON_TERMINAUX 94
#define MAX_TERMINAUX 95
#define MAX_REGLES 50
#define MAX_PRODUCTION 256

// Ensemble des non-terminaux
typedef struct {
    char symboles[MAX_NON_TERMINAUX];
    int taille;
} NonTerminaux;

// Ensemble des terminaux
typedef struct {
    char symboles[MAX_TERMINAUX];
    int taille;
} Terminaux;

// Représentation d'une règle A -> production
typedef struct {
    char gauche;
    char droite[MAX_PRODUCTION];
    int longueur;
} Regle;

// Ensemble de règles
typedef struct {
    Regle regles[MAX_REGLES];
    int nb_regles;
} Regles;

// Représentation d'une grammaire G = (V, Sigma, R, S)
typedef struct {
    NonTerminaux V;
    Terminaux Sigma;
    Regles R;
    char S;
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


// Déclarations des fonctions de structures.c

void initialiser_grammaire(Grammaire *g);

void ajouter_non_terminal(NonTerminaux *V, char symbole);

void ajouter_terminal(Terminaux *Sigma, char symbole);

void ajouter_regle(Regles *R, char gauche, char *droite, int longueur);

void initialiser_ensemble(Ensemble *e);

void ajouter_symbole(Ensemble *e, char symbole);

int appartient(Ensemble *e, char symbole);

#endif