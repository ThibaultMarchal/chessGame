#include <stdio.h>
#include <stdlib.h>
#include "../inc/algo_joueur.h"
#include "../inc/specification.h"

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

void copy_board(element board[],element newBoard[]){
    for (int i=0;i<64;i++){
        newBoard[i].color=board[i].color;
        newBoard[i].piece_t=board[i].piece_t;
    }
}

void ajout_noeud(Noeud *noeud,coup coup, enum couleur color,element board[],int * cntr){
    element newBoard[64];
    (*noeud).color=color;
 
    copy_board(board,newBoard);
    Coup(newBoard,coup,&color);
    copy_board(newBoard,(*noeud).board);

    (*noeud).c.avance_x=coup.avance_x;
    (*noeud).c.avance_y=coup.avance_y;
    (*noeud).c.position_coup=coup.position_coup;

    color=(*noeud).color;
    (*noeud).coup_precendent=*cntr;
    (*noeud).evaluation=evaluationMateriel(newBoard,color);
    *cntr+=1;
}

void noeuds(Noeud liste[],element board[],enum couleur color){
    int cntr=0;
    for (int k=0;k<64;k++){
        if (board[k].color==color){
            coup coup;
            coup.position_coup=k;

            if (board[k].piece_t==Pion){
                
                
                int coups[3]={-1,0,1};
                for (int i=0;i<3;i++){
                    for (int j=0;j<3;j++){
                        coup.avance_x=coups[i];
                        coup.avance_y=coups[j];
                        if (testCoupLegal(board,coup,color)==1){
                            ajout_noeud(&liste[cntr],coup,color,board,&cntr);
                            printf("Pion");
                        }
                    }
                }    
            }


            if (board[k].piece_t==Tour){
                
                
                for (int i=-7;i<8;i++){
                    
                    coup.avance_x=i;
                    coup.avance_y=0;
                    if (testCoupLegal(board,coup,color)==1){
                        ajout_noeud(&liste[cntr],coup,color,board,&cntr);
                        printf("Tour");
                    }

                    coup.avance_x=0;
                    coup.avance_y=i;
                    if (testCoupLegal(board,coup,color)==1){
                        ajout_noeud(&liste[cntr],coup,color,board,&cntr);
                        printf("Tour");
                    }

                }    
            }

            if (board[k].piece_t==Dame){
                
                
                for (int i=-7;i<8;i++){
                    
                    coup.avance_x=i;
                    coup.avance_y=0;
                    if (testCoupLegal(board,coup,color)==1){
                        ajout_noeud(&liste[cntr],coup,color,board,&cntr);
                        printf("Dame");
                    }

                    coup.avance_x=0;
                    coup.avance_y=i;
                    if (testCoupLegal(board,coup,color)==1){
                        ajout_noeud(&liste[cntr],coup,color,board,&cntr);
                        printf("Dame");
                    }

                }
                for (int i=-7;i<8;i++){
                    
                    coup.avance_x=i;
                    coup.avance_y=i;
                    if (testCoupLegal(board,coup,color)==1){
                        ajout_noeud(&liste[cntr],coup,color,board,&cntr);
                        printf("Dame");
                    }

                    coup.avance_x=-i;
                    coup.avance_y=i;
                    if (testCoupLegal(board,coup,color)==1){
                        ajout_noeud(&liste[cntr],coup,color,board,&cntr);
                        printf("Dame");
                    }
                }    
            }

            if (board[k].piece_t==Fou){
                
                for (int i=-7;i<8;i++){
                    
                    coup.avance_x=i;
                    coup.avance_y=i;
                    if (testCoupLegal(board,coup,color)==1){
                        ajout_noeud(&liste[cntr],coup,color,board,&cntr);
                        printf("Fou");
                    }

                    coup.avance_x=-i;
                    coup.avance_y=i;
                    if (testCoupLegal(board,coup,color)==1){
                        ajout_noeud(&liste[cntr],coup,color,board,&cntr);
                        printf("Fou");
                    }
                }   
            }
            if (board[k].piece_t==Cavalier){
                
                
                int coups[4]={-1,1,2,-2};
                for (int i=0;i<4;i++){
                    for (int j=0;j<4;j++){
                        coup.avance_x=coups[i];
                        coup.avance_y=coups[j];
                        if (testCoupLegal(board,coup,color)==1){
                            ajout_noeud(&liste[cntr],coup,color,board,&cntr);
                            printf("Cavalier");
                        }
                    }
                }    
            }
        }
    }  
}

void multiNoeuds(){
    
}
void bestMouv(element board[],enum couleur * color){

    Noeud listeNoeud[1024];

    for (int i=0;i<1024;i++){
        listeNoeud[i].evaluation=0.0;
    }

    noeuds(listeNoeud,board,*color);
    Noeud max;
    max.evaluation=-1.0;
    for (int i=0;i<1024;i++){
        if (listeNoeud[i].evaluation>max.evaluation){
            
            max.c.avance_x=listeNoeud[i].c.avance_x;
            max.c.avance_y=listeNoeud[i].c.avance_y;
            max.c.position_coup=listeNoeud[i].c.position_coup;
            
            max.color=*color;
            max.evaluation=listeNoeud[i].evaluation;
            max.coup_precendent=listeNoeud[i].coup_precendent;
            copy_board(max.board,listeNoeud[i].board);
            printf("%d \n",max.c.position_coup);
            printf("%f \n",max.evaluation);
        }    
    }
    Coup(board,max.c,color);
}
