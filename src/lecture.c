
#include <stdio.h>
#include "structures.h"

// Lire une grammaire depuis un fichier
int lire_grammaire(char *nom_fichier, Grammaire *g) {

    FILE *fichier = fopen(nom_fichier, "r");

    if (fichier == NULL) {
        printf("Erreur lors de l'ouverture du fichier.\n");
        return 0;
    }

    initialiser_grammaire(g);

    char ligne[300];

    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {

        char gauche = ligne[0];

        // Chercher les deux-points
        char *droite = ligne + 2;

        // Supprimer le retour à la ligne
        int longueur = 0;

        while (droite[longueur] != '\0' &&
               droite[longueur] != '\n') {
            longueur++;
        }

        droite[longueur] = '\0';

        // Ajouter le non-terminal à gauche
        ajouter_non_terminal(&g->V, gauche);

        // Définir le symbole initial
        if (g->R.nb_regles == 0) {
            g->S = gauche;
        }

        // Parcourir la production
        for (int i = 0; i < longueur; i++) {

            if (droite[i] == '$') {

                ajouter_non_terminal(&g->V, droite[i + 1]);
                i++;

            } else {

                ajouter_terminal(&g->Sigma, droite[i]);
            }
        }

        // Ajouter la règle
        ajouter_regle(&g->R, gauche, droite, longueur);
    }

    fclose(fichier);

    return 1;
}
