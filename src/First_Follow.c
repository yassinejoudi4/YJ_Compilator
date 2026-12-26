
#include "First_Follow.h"

// Initialiser les ensembles PREMIER
void initialiser_premier(Ensemble premier[], int nb_non_terminaux) {

    // Parcourir chaque non-terminal
    for (int i = 0; i < nb_non_terminaux; i++) {

        // Initialiser son ensemble PREMIER à vide
        // taille = 0 et contient_epsilon = 0
        initialiser_ensemble(&premier[i]);
    }
}


// Rechercher l'indice d'un non-terminal
int indice_non_terminal(Grammaire *g, char symbole) {

    // Parcourir la liste des non-terminaux de la grammaire
    for (int i = 0; i < g->V.taille; i++) {

        // Vérifier si le non-terminal recherché correspond
        // au symbole situé à la position i
        if (g->V.symboles[i] == symbole) {

            // Retourner sa position dans le tableau
            return i;
        }
    }

    // Retourner -1 si le symbole n'existe pas
    return -1;
}


// Calculer PREMIER d'une production
void calculer_premier_production(
    Grammaire *g,
    Ensemble premier[],
    char *production,
    Ensemble *resultat
) {

    // Commencer avec un ensemble résultat vide
    initialiser_ensemble(resultat);

    // Vérifier si la production est vide
    if (production[0] == '\0') {

        // Une production vide possède uniquement epsilon dans PREMIER
        resultat->contient_epsilon = 1;

        // Terminer la fonction
        return;
    }

    // Indice permettant de parcourir la production
    int i = 0;

    // Parcourir la production de gauche à droite
    while (production[i] != '\0') {

        // CAS 1 : le symbole actuel est un terminal
        if (production[i] != '$') {

            // Vérifier que le terminal n'est pas déjà présent
            if (!appartient(resultat, production[i])) {

                // Ajouter le terminal à l'ensemble résultat
                ajouter_symbole(resultat, production[i]);
            }

            // Un terminal arrête le calcul de PREMIER
            return;
        }

        // CAS 2 : le symbole actuel est un non-terminal
        // Dans notre format, $ est suivi du nom du non-terminal
        char symbole = production[i + 1];

        // Rechercher la position de ce non-terminal dans V
        int indice = indice_non_terminal(g, symbole);

        // Vérifier que le non-terminal existe
        if (indice == -1) {
            return;
        }

        // Parcourir les terminaux de PREMIER de ce non-terminal
        for (int j = 0; j < premier[indice].taille; j++) {

            // Récupérer un terminal de son ensemble PREMIER
            char terminal = premier[indice].symboles[j];

            // Vérifier qu'il n'est pas déjà dans le résultat
            if (!appartient(resultat, terminal)) {

                // Ajouter ce terminal au résultat
                ajouter_symbole(resultat, terminal);
            }
        }

        // Vérifier si le non-terminal peut produire epsilon
        if (!premier[indice].contient_epsilon) {

            // S'il ne peut pas produire epsilon,
            // aucun symbole suivant ne peut commencer la production
            return;
        }

        // S'il peut produire epsilon, continuer avec le symbole suivant
        // On avance de deux positions : $ puis le nom du non-terminal
        i += 2;
    }

    // Si tous les symboles peuvent produire epsilon,
    // alors toute la production peut être vide
    resultat->contient_epsilon = 1;
}


// Calculer PREMIER de tous les non-terminaux
void calculer_premier(Grammaire *g, Ensemble premier[]) {

    // Indique si au moins un ensemble a été modifié
    int changement;

    // Répéter les calculs tant que les ensembles évoluent
    do {

        // Au début de chaque passage, aucun changement n'est constaté
        changement = 0;

        // Parcourir toutes les règles de la grammaire
        for (int i = 0; i < g->R.nb_regles; i++) {

            // Récupérer la règle actuelle
            Regle *r = &g->R.regles[i];

            // Trouver l'indice du non-terminal à gauche de la règle
            int indice = indice_non_terminal(g, r->gauche);

            // Créer un ensemble temporaire pour le résultat
            Ensemble resultat;

            // Calculer PREMIER de la production à droite de la règle
            calculer_premier_production(
                g, premier, r->droite, &resultat
            );

            // Parcourir les terminaux obtenus
            for (int j = 0; j < resultat.taille; j++) {

                // Récupérer un terminal du résultat
                char symbole = resultat.symboles[j];

                // Vérifier s'il est déjà dans PREMIER du membre gauche
                if (!appartient(&premier[indice], symbole)) {

                    // Ajouter le nouveau terminal
                    ajouter_symbole(&premier[indice], symbole);

                    // Signaler qu'un changement a eu lieu
                    changement = 1;
                }
            }

            // Vérifier si epsilon doit être ajouté
            if (resultat.contient_epsilon &&
                !premier[indice].contient_epsilon) {

                // Ajouter epsilon à PREMIER du membre gauche
                premier[indice].contient_epsilon = 1;

                // Signaler le changement
                changement = 1;
            }
        }

    // Recommencer si au moins un ensemble a changé
    } while (changement);
}


// Initialiser les ensembles SUIVANT
void initialiser_suivant(Ensemble suivant[], int nb_non_terminaux) {

    // Parcourir tous les non-terminaux
    for (int i = 0; i < nb_non_terminaux; i++) {

        // Initialiser chaque ensemble SUIVANT à vide
        initialiser_ensemble(&suivant[i]);
    }
}


// Calculer les ensembles SUIVANT
void calculer_suivant(
    Grammaire *g,
    Ensemble premier[],
    Ensemble suivant[]
) {

    // Rechercher l'indice du symbole initial S
    int indice = indice_non_terminal(g, g->S);

    // Vérifier que le symbole initial existe
    if (indice != -1) {

        // Ajouter le symbole de fin de chaîne à SUIVANT(S)
        // Dans notre représentation, $ représente ce symbole
        ajouter_symbole(&suivant[indice], '$');
    }

    // Indique si un ensemble SUIVANT a été modifié
    int changement;

    // Répéter les calculs jusqu'à stabilisation
    do {

        // Réinitialiser l'indicateur de changement
        changement = 0;

        // Parcourir toutes les règles de la grammaire
        for (int i = 0; i < g->R.nb_regles; i++) {

            // Récupérer la règle actuelle
            Regle *r = &g->R.regles[i];

            // Rechercher l'indice du membre gauche X
            int indice_gauche = indice_non_terminal(g, r->gauche);

            // Parcourir les caractères de la production
            for (int j = 0; j < r->longueur; j++) {

                // Vérifier si le caractère correspond au début
                // de la représentation d'un non-terminal ($A)
                if (r->droite[j] == '$') {

                    // Récupérer le nom du non-terminal A
                    char symbole = r->droite[j + 1];

                    // Rechercher sa position dans V
                    int indice_symbole = indice_non_terminal(g, symbole);

                    // Vérifier que le non-terminal existe
                    if (indice_symbole == -1) {

                        // Passer le nom du non-terminal
                        j++;

                        // Continuer le parcours
                        continue;
                    }

                    // Créer un ensemble temporaire
                    Ensemble resultat;

                    // Calculer PREMIER du suffixe situé après A
                    // Le suffixe commence deux caractères après j :
                    // le caractère $ et le nom de A
                    calculer_premier_production(
                        g, premier, &r->droite[j + 2], &resultat
                    );

                    // Ajouter les terminaux de PREMIER(suffixe)
                    // dans SUIVANT(A)
                    for (int k = 0; k < resultat.taille; k++) {

                        // Récupérer un terminal du résultat
                        char terminal = resultat.symboles[k];

                        // Vérifier s'il est déjà dans SUIVANT(A)
                        if (!appartient(&suivant[indice_symbole], terminal)) {

                            // Ajouter le terminal
                            ajouter_symbole(
                                &suivant[indice_symbole], terminal
                            );

                            // Signaler le changement
                            changement = 1;
                        }
                    }

                    // Si le suffixe peut produire epsilon
                    if (resultat.contient_epsilon) {

                        // Ajouter SUIVANT(X) à SUIVANT(A)
                        for (int k = 0; k < suivant[indice_gauche].taille; k++) {

                            // Récupérer un symbole de SUIVANT(X)
                            char terminal = suivant[indice_gauche].symboles[k];

                            // Vérifier s'il est déjà dans SUIVANT(A)
                            if (!appartient(&suivant[indice_symbole], terminal)) {

                                // Ajouter le symbole
                                ajouter_symbole(
                                    &suivant[indice_symbole], terminal
                                );

                                // Signaler le changement
                                changement = 1;
                            }
                        }
                    }

                    // Passer le caractère du nom du non-terminal
                    // pour ne pas le traiter comme un terminal
                    j++;
                }
            }
        }

    // Recommencer tant qu'au moins un ensemble a changé
    } while (changement);
}
