#include "predictions.h"

// Initialiser les ensembles de prédictions
void initialiser_predictions(Ensemble predictions[], int nb_regles) {

    // Parcourir toutes les règles
    for (int i = 0; i < nb_regles; i++) {

        // Initialiser l'ensemble de prédictions de la règle i
        initialiser_ensemble(&predictions[i]);
    }
}


// Calculer les prédictions de toutes les règles
void calculer_predictions(
    Grammaire *g,
    Ensemble premier[],
    Ensemble suivant[],
    Ensemble predictions[]
) {

    // Parcourir toutes les règles de la grammaire
    for (int i = 0; i < g->R.nb_regles; i++) {

        // Récupérer la règle actuelle
        Regle *r = &g->R.regles[i];

        // Rechercher l'indice du non-terminal situé à gauche de la règle
        int indice = indice_non_terminal(g, r->gauche);

        // Calculer FIRST de la production située à droite
        Ensemble resultat;
        calculer_premier_production(
            g, premier, r->droite, &resultat
        );

        // Copier les terminaux de FIRST(production)
        // dans l'ensemble de prédictions de cette règle
        for (int j = 0; j < resultat.taille; j++) {

            // Récupérer un terminal
            char symbole = resultat.symboles[j];

            // Vérifier qu'il n'est pas déjà présent
            if (!appartient(&predictions[i], symbole)) {

                // Ajouter le terminal aux prédictions
                ajouter_symbole(&predictions[i], symbole);
            }
        }

        // Si FIRST(production) contient epsilon
        if (resultat.contient_epsilon) {

            // Ajouter FOLLOW du non-terminal situé à gauche
            // dans l'ensemble de prédictions
            for (int j = 0; j < suivant[indice].taille; j++) {

                // Récupérer un symbole de FOLLOW
                char symbole = suivant[indice].symboles[j];

                // Vérifier qu'il n'est pas déjà présent
                if (!appartient(&predictions[i], symbole)) {

                    // Ajouter ce symbole aux prédictions
                    ajouter_symbole(&predictions[i], symbole);
                }
            }
        }
    }
}