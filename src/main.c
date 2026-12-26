#include <stdio.h>
#include <stdlib.h>

#include "lecture.h"
#include "First_Follow.h"
#include "predictions.h"
#include "algoLL1.h"
#include "tableLL1.h"

int main(int argc, char *argv[]) {

    // Vérifier qu'un fichier de grammaire a été fourni
    if (argc != 2) {
        printf("Utilisation : %s fichier_grammaire\n", argv[0]);
        return 1;
    }

    // Déclarer la grammaire
    Grammaire g;

    // Lire la grammaire depuis le fichier
    if (!lire_grammaire(argv[1], &g)) {
        return 1;
    }

    // Déclarer les ensembles FIRST et FOLLOW
    Ensemble premier[MAX_NON_TERMINAUX];
    Ensemble suivant[MAX_NON_TERMINAUX];

    // Déclarer les ensembles de prédictions
    Ensemble predictions[MAX_REGLES];

    // Initialiser et calculer FIRST
    initialiser_premier(premier, g.V.taille);
    calculer_premier(&g, premier);

    // Initialiser et calculer FOLLOW
    initialiser_suivant(suivant, g.V.taille);
    calculer_suivant(&g, premier, suivant);

    // Initialiser et calculer les prédictions
    initialiser_predictions(predictions, g.R.nb_regles);
    calculer_predictions(&g, premier, suivant, predictions);

    // Vérifier si la grammaire est LL(1)
    if (!verifier_LL1(&g, predictions)) {
        printf("La grammaire n'est pas LL(1).\n");
        return 1;
    }

    printf("La grammaire est LL(1).\n");

    // Déclarer la table LL(1)
    // static évite de placer cette grande structure sur la pile
    static TableLL1 table;

    // Initialiser la table
    initialiser_table(&table, &g);

    // Construire la table
    if (!construire_table(&table, &g, predictions)) {
        printf("Erreur lors de la construction de la table.\n");
        return 1;
    }

    // Afficher la table
    afficher_table(&table);

    return 0;
}