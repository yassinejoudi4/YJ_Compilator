
#include "First_Follow.h"

// Initialiser les ensembles PREMIER
void initialiser_premier(Ensemble premier[], int nb_non_terminaux) {
    for (int i = 0; i < nb_non_terminaux; i++) {
        initialiser_ensemble(&premier[i]);
    }
}

// Rechercher l'indice d'un non-terminal
int indice_non_terminal(Grammaire *g, char symbole) {
    for (int i = 0; i < g->V.taille; i++) {
        if (g->V.symboles[i] == symbole) {
            return i;
        }
    }

    return -1;
}

// Calculer PREMIER d'une production
void calculer_premier_production(
    Grammaire *g,
    Ensemble premier[],
    char *production,
    Ensemble *resultat
) {
    initialiser_ensemble(resultat);

    // Production vide
    if (production[0] == '\0') {
        resultat->contient_epsilon = 1;
        return;
    }
}
    int i = 0;

    while (production[i] != '\0') {

        // Cas d'un terminal
        if (production[i] != '$') {

            if (!appartient(resultat, production[i])) {
                ajouter_symbole(resultat, production[i]);
            }

            return;
        }

        // Cas d'un non-terminal
        char symbole = production[i + 1];

        int indice = indice_non_terminal(g, symbole);

        if (indice == -1) {
            return;
        }

        // Ajouter les terminaux de PREMIER du non-terminal
        for (int j = 0; j < premier[indice].taille; j++) {

            char terminal = premier[indice].symboles[j];

            if (!appartient(resultat, terminal)) {
                ajouter_symbole(resultat, terminal);
            }
        }

        // Si le non-terminal ne produit pas epsilon, on s'arrête
        if (!premier[indice].contient_epsilon) {
            return;
        }

        // Sinon, on passe au symbole suivant
        i += 2;
    }

    // Tous les symboles peuvent produire epsilon
    resultat->contient_epsilon = 1;


// Calculer PREMIER de tous les non-terminaux
void calculer_premier(Grammaire *g, Ensemble premier[]) {

    int changement;

    do {
        changement = 0;

        for (int i = 0; i < g->R.nb_regles; i++) {

            Regle *r = &g->R.regles[i];

            int indice = indice_non_terminal(g, r->gauche);

            Ensemble resultat;

            calculer_premier_production(
                g, premier, r->droite, &resultat
            );

            // Ajouter les terminaux obtenus
            for (int j = 0; j < resultat.taille; j++) {

                char symbole = resultat.symboles[j];

                if (!appartient(&premier[indice], symbole)) {
                    ajouter_symbole(&premier[indice], symbole);
                    changement = 1;
                }
            }

            // Ajouter epsilon si nécessaire
            if (resultat.contient_epsilon &&
                !premier[indice].contient_epsilon) {

                premier[indice].contient_epsilon = 1;
                changement = 1;
            }
        }

    } while (changement);
}

// Initialiser les ensembles SUIVANT
void initialiser_suivant(Ensemble suivant[], int nb_non_terminaux) {
    for (int i = 0; i < nb_non_terminaux; i++) {
        initialiser_ensemble(&suivant[i]);
    }
}


// Calculer les ensembles SUIVANT
void calculer_suivant(Grammaire *g, Ensemble premier[], Ensemble suivant[]) {

    int indice = indice_non_terminal(g, g->S);

    if (indice != -1) {
        ajouter_symbole(&suivant[indice], '$');
    }

    int changement;

    do {
        changement = 0;

        // Parcourir toutes les règles
        for (int i = 0; i < g->R.nb_regles; i++) {

            Regle *r = &g->R.regles[i];

            int indice_gauche = indice_non_terminal(g, r->gauche);

            // Parcourir la production
            for (int j = 0; j < r->longueur; j++) {

                if (r->droite[j] == '$') {

                    char symbole = r->droite[j + 1];

                    int indice_symbole = indice_non_terminal(g, symbole);

                    if (indice_symbole == -1) {
                        j++;
                        continue;
                    }

                    // Calculer PREMIER du suffixe
                    Ensemble resultat;

                    calculer_premier_production(
                        g, premier, &r->droite[j + 2], &resultat
                    );

                    // Ajouter les terminaux de PREMIER du suffixe
                    for (int k = 0; k < resultat.taille; k++) {

                        char terminal = resultat.symboles[k];

                        if (!appartient(&suivant[indice_symbole], terminal)) {
                            ajouter_symbole(&suivant[indice_symbole], terminal);
                            changement = 1;
                        }
                    }

                    // Si le suffixe peut produire epsilon,
                    // ajouter SUIVANT du membre gauche
                    if (resultat.contient_epsilon) {

                        for (int k = 0; k < suivant[indice_gauche].taille; k++) {

                            char terminal = suivant[indice_gauche].symboles[k];

                            if (!appartient(&suivant[indice_symbole], terminal)) {
                                ajouter_symbole(&suivant[indice_symbole], terminal);
                                changement = 1;
                            }
                        }
                    }

                    j++;
                }
            }
        }

    } while (changement);
}
