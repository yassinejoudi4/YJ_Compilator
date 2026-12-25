#include <stdio.h>
#include <string.h>
#include "tableLL1.h"

// Initialiser la table LL(1)
void initialiser_table(TableLL1 *table, Grammaire *g) {

    // Copier les non-terminaux dans les lignes de la table
    table->nb_non_terminaux = g->V.taille;

    for (int i = 0; i < g->V.taille; i++) {
        table->non_terminaux[i] = g->V.symboles[i];
    }

    // Copier les terminaux dans les colonnes de la table
    table->nb_terminaux = g->Sigma.taille;

    for (int i = 0; i < g->Sigma.taille; i++) {
        table->terminaux[i] = g->Sigma.symboles[i];
    }

    // Ajouter le symbole de fin de chaîne $
    int existe = 0;

    for (int i = 0; i < table->nb_terminaux; i++) {
        if (table->terminaux[i] == '$') {
            existe = 1;
            break;
        }
    }

    if (!existe) {
        table->terminaux[table->nb_terminaux] = '$';
        table->nb_terminaux++;
    }

    // Initialiser toutes les cases à vide
    for (int i = 0; i < table->nb_non_terminaux; i++) {
        for (int j = 0; j < table->nb_terminaux; j++) {
            table->cases[i][j][0] = '\0';
        }
    }
}


// Construire la table LL(1)
int construire_table(
    TableLL1 *table,
    Grammaire *g,
    Ensemble predictions[]
) {

    // Parcourir toutes les règles
    for (int i = 0; i < g->R.nb_regles; i++) {

        // Récupérer la règle actuelle
        Regle *r = &g->R.regles[i];

        // Rechercher la ligne correspondant au membre gauche
        int ligne = -1;

        for (int j = 0; j < table->nb_non_terminaux; j++) {
            if (table->non_terminaux[j] == r->gauche) {
                ligne = j;
                break;
            }
        }

        // Vérifier que le non-terminal existe
        if (ligne == -1) {
            return 0;
        }

        // Parcourir les prédictions de la règle
        for (int j = 0; j < predictions[i].taille; j++) {

            char symbole = predictions[i].symboles[j];

            // Rechercher la colonne correspondant au terminal
            int colonne = -1;

            for (int k = 0; k < table->nb_terminaux; k++) {
                if (table->terminaux[k] == symbole) {
                    colonne = k;
                    break;
                }
            }

            // Vérifier que le terminal existe
            if (colonne == -1) {
                return 0;
            }

            // Vérifier si la case est déjà occupée
            if (table->cases[ligne][colonne][0] != '\0') {
                return 0;
            }

            // Copier la production dans la case
            strcpy(table->cases[ligne][colonne], r->droite);

            // Représenter epsilon par $
            if (r->longueur == 0) {
                strcpy(table->cases[ligne][colonne], "$");
            }
        }
    }

    return 1;
}


// Afficher la table LL(1)
void afficher_table(TableLL1 *table) {

    // Afficher les en-têtes des colonnes
    printf("\t");

    for (int j = 0; j < table->nb_terminaux; j++) {
        printf("%c", table->terminaux[j]);

        if (j < table->nb_terminaux - 1) {
            printf("\t");
        }
    }

    printf("\n");

    // Afficher chaque ligne de la table
    for (int i = 0; i < table->nb_non_terminaux; i++) {

        // Afficher le non-terminal correspondant à la ligne
        printf("%c", table->non_terminaux[i]);

        // Afficher les cases de cette ligne
        for (int j = 0; j < table->nb_terminaux; j++) {
            printf("\t%s", table->cases[i][j]);
        }

        printf("\n");
    }
}