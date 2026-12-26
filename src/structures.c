
#include "structures.h"

// Initialiser une grammaire
void initialiser_grammaire(Grammaire *g) {
    g->V.taille = 0;
    g->Sigma.taille = 0;
    g->R.nb_regles = 0;
}

// Ajouter un non-terminal
void ajouter_non_terminal(NonTerminaux *V, char symbole) {

    // Vérifier si le non-terminal existe déjà
    for (int i = 0; i < V->taille; i++) {
        if (V->symboles[i] == symbole) {
            return;
        }
    }

    // Ajouter uniquement s'il n'existe pas
    V->symboles[V->taille] = symbole;
    V->taille++;
}

// Ajouter un terminal
void ajouter_terminal(Terminaux *Sigma, char symbole) {

    for (int i = 0; i < Sigma->taille; i++) {
        if (Sigma->symboles[i] == symbole) {
            return;
        }
    }

    Sigma->symboles[Sigma->taille] = symbole;
    Sigma->taille++;
}

// Ajouter une règle
void ajouter_regle(Regles *R, char gauche, char *droite, int longueur) {
    Regle *r = &R->regles[R->nb_regles];

    r->gauche = gauche;

    for (int i = 0; i < longueur; i++) {
        r->droite[i] = droite[i];
    }

    r->droite[longueur] = '\0';
    r->longueur = longueur;

    R->nb_regles++;
}

// Initialiser un ensemble
void initialiser_ensemble(Ensemble *e) {
    e->taille = 0;
    e->contient_epsilon = 0;
}

// Ajouter un symbole à un ensemble
void ajouter_symbole(Ensemble *e, char symbole) {
    e->symboles[e->taille] = symbole;
    e->taille++;
}

// Vérifier si un symbole appartient à un ensemble
int appartient(Ensemble *e, char symbole) {
    for (int i = 0; i < e->taille; i++) {
        if (e->symboles[i] == symbole) {
            return 1;
        }
    }

    return 0;
}
