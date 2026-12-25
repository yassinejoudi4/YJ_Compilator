#include "algoLL1.h"

// Vérifier si une grammaire est LL(1)
int verifier_LL1(Grammaire *g, Ensemble predictions[]) {

    // Parcourir toutes les paires de règles
    for (int i = 0; i < g->R.nb_regles; i++) {

        for (int j = i + 1; j < g->R.nb_regles; j++) {

            // Récupérer les deux règles
            Regle *r1 = &g->R.regles[i];
            Regle *r2 = &g->R.regles[j];

            // Vérifier que les deux règles ont le même membre gauche
            if (r1->gauche == r2->gauche) {

                // Comparer leurs ensembles de prédictions
                for (int k = 0; k < predictions[i].taille; k++) {

                    // Récupérer un symbole de prédiction de la première règle
                    char symbole = predictions[i].symboles[k];

                    // Vérifier s'il appartient aussi à la deuxième règle
                    if (appartient(&predictions[j], symbole)) {

                        // Un symbole commun signifie que la grammaire
                        // n'est pas LL(1)
                        return 0;
                    }
                }
            }
        }
    }

    // Aucun chevauchement trouvé : la grammaire est LL(1)
    return 1;
}