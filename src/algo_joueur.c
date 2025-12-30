#include <stdio.h>
#include <stdlib.h>
#include "../inc/algo_joueur.h"

double** NewMat(int nl, int nc) { 
    int i;
    double **p=NULL;
    if ( (p=calloc(nl,sizeof(*p))) == NULL) return NULL;
    if ( (*p=calloc(nl*nc,sizeof(**p))) == NULL) { free(p); return NULL;}
    for (i=1;i<nl; i++) {p[i]=p[i-1]+nc;} /* ou bien for (c=p; c=p+nl; c++) *c=*(c-1)+nc;*/
    return p;
}

int poidPiece(element piece){
    if (piece.piece_t==Pion){return 1;}
    if (piece.piece_t==Cavalier){return 3;}
    if (piece.piece_t==Tour){return 5;}
    if (piece.piece_t==Fou){return 3;}
    if (piece.piece_t==Dame){return 9;}
    if (piece.piece_t==Roi){return 0;}
    if (piece.piece_t==Vide){return 0;}
}

float evaluationMateriel(element board[],enum couleur c){
    int sum_c=0;
    int sum_nc=0;
    for (int i=0;i<64;i++){
        if (board[i].color==c){
            sum_c+=poidPiece(board[i]);
        }
        if (board[i].color!=Vide && board[i].color!=c){
            sum_nc+=poidPiece(board[i]);
        }
    }
    float eval =sum_c*(1.0/sum_nc);
    return eval;
}

int graphe(element board[],enum couleur c){
    for (int i=0;i<64;i++){
        if (board[i].color==c){
            if (board[i].piece_t==Pion){
                coup ci;
                ci.position_coup=i;
                ci.avance_x=1;
                
            }
        }
    }
}

