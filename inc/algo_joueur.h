#ifndef FICHIER_ALGO_JOUEUR_H
#define FICHIER_ALGO_JOUEUR_H
#include <stdio.h>
#include <stdlib.h>
#include "../inc/specification.h"

struct Noeud{
    element board[64];
    float evaluation;
    coup c;
    int coup_precendent;
    enum couleur color;
} typedef Noeud;

/*evaluation d'un board donnée et d'une couleur donnée*/

float evaluationMateriel(element board[],enum couleur c);

/*copie d'un tableau board dans un tableau newboard*/

void copy_board(element board[],element newBoard[]);

/*fonction qui créer un noeud et l'ajoute dans une liste de noeud et qui augmente le compteur de noeud cntr on lui donne toute les infos pour construire un noeud*/

void ajout_noeud(Noeud *noeud,coup coup, enum couleur color,element board[],int * cntr);

/*fonction qui créer le graphe fonction du board initiale et de la couleur du joueur*/

void noeuds(Noeud liste[],element board[],enum couleur color);

/*fonction qui regarde le meilleur mouvement a faire pour la couleur*/

void bestMouv(element board[],enum couleur * color);

#endif