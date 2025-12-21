#include <stdio.h>
#include <stdlib.h>
#include "../inc/specification.h"
int N=7;

void affichage_board(element board[]){
    for (int j=0;j<=N;j++){
        for (int i=0;i<=N;i++){
        printf("| %d",board[j*(N+1)+i].piece_t);
        };
        
        printf(" |\n");
        printf("--------------------------\n");
    };
}

int abs_v(int a){
    if (a<0){
        return -a;
    };
    return a;
}

int min_abs(int a,int b){
    if (abs_v(a)>abs_v(b)){
        return b;
    }
    if (abs_v(b)>=abs_v(a)){
        return a;
    }
}

int sgn(int a){
    if (a>=0){
        return 1;
    }
    else{
        return -1;
    }
    
}

void init_board(element board[]){

    /* on initialise l'echequier avec toute les cases vides */
    for (int i=0;i<=64;i++){
        board[i].color=Rien;
        board[i].piece_t=Vide;
    }

    /* mise en place des pions blancs */ 
    for (int i=0;i<=N+1;i++){
        board[N+i].piece_t=Pion;
        board[N+i].color=Blanc;
    };

    /* mise en place des pions noirs */ 
    for (int i=0;i<=N+1;i++){
        board[(N+1)*(N-1)+i].piece_t=Pion;
        board[(N+1)*(N-1)+i].color=Noir;
    };

    /* mise en place des atouts blancs*/ 
    board[0].piece_t=Tour;
    board[0].color=Blanc;
    board[7].piece_t=Tour;
    board[7].color=Blanc;
    board[1].piece_t=Cavalier;
    board[1].color=Blanc;
    board[6].piece_t=Cavalier;
    board[6].color=Blanc;
    board[2].piece_t=Fou;
    board[2].color=Blanc;
    board[5].piece_t=Fou;
    board[5].color=Blanc;
    board[3].piece_t=Dame;
    board[3].color=Blanc;
    board[4].piece_t=Roi;
    board[4].color=Blanc;

    int b=1;
    /* mise en place des atouts noirs*/ 
    board[(N+b)*N+0].piece_t=Tour;
    board[(N+b)*N+0].color=Noir;
    board[(N+b)*N+7].piece_t=Tour;
    board[(N+b)*N+7].color=Noir;
    board[(N+b)*N+1].piece_t=Cavalier;
    board[(N+b)*N+1].color=Noir;
    board[(N+b)*N+6].piece_t=Cavalier;
    board[(N+b)*N+6].color=Noir;
    board[(N+b)*N+2].piece_t=Fou;
    board[(N+b)*N+2].color=Noir;
    board[(N+b)*N+5].piece_t=Fou;
    board[(N+b)*N+5].color=Noir;
    board[(N+b)*N+3].piece_t=Dame;
    board[(N+b)*N+3].color=Noir;
    board[(N+b)*N+4].piece_t=Roi;
    board[(N+b)*N+4].color=Noir;

}

int coupPion(element board[], coup c){
    if (((c.avance_y==1 && board[c.position_coup].color==Blanc)||(c.avance_y==-1 && board[c.position_coup].color==Noir)) && c.avance_x==0){
        if (board[c.position_coup+c.avance_y*(N+1)].piece_t!=Vide){
            return 0;
        }
        return 1;
    };
    if ((c.avance_y==1 && board[c.position_coup].color==Blanc)||(c.avance_y==-1 && board[c.position_coup].color==Noir)){
        if (board[c.position_coup+(N+1)*c.avance_y+c.avance_y].color!=board[c.position_coup].color && board[c.position_coup+(N+1)*c.avance_y+c.avance_y].color!=Rien){
            return 1;
        }
    }

    if ((c.avance_y==2 && board[c.position_coup].color==Blanc && c.position_coup/8==1)||(c.avance_y==-2 && board[c.position_coup].color==Noir && c.position_coup/8==7)){
        if (c.avance_x==0){
            if (board[c.position_coup].color==Blanc && (board[c.position_coup+c.avance_y*(N+1)].piece_t!=Vide || board[c.position_coup+c.avance_y*(N+1)*2].piece_t!=Vide)){
                return 0;
            }
            if (board[c.position_coup].color==Noir && (board[c.position_coup-c.avance_y*(N+1)].piece_t!=Vide || board[c.position_coup-c.avance_y*(N+1)*2].piece_t!=Vide)){
                return 0;
            }
            return 1;
        }
    }
    return 0;
}

int coupDame(element board[],coup c){
    if (c.avance_x==0 || c.avance_y==0){
        return 1;
    };
    if (abs_v(c.avance_x)==abs_v(c.avance_y)){
        return 1;
    };
    return 0;
}

int coupRoi(coup c){
    if (abs_v(c.avance_y)<=1 && abs_v(c.avance_x)<=1){
        return 1;
    };
    return 0;
}

int coupFou(coup c){
    if (abs_v(c.avance_x)==abs_v(c.avance_y)){
        return 1;
    };
    return 0;
}

int coupTour(coup c){
    if (c.avance_x==0 || c.avance_y==0){
        return 1;
    };
    return 0;
}

int coupCavalier(coup c){
    if ((abs_v(c.avance_x)==1 && abs_v(c.avance_y)==2) || (abs_v(c.avance_x)==2 && abs_v(c.avance_y)==1)){
        return 1;
    };
    return 0;
}

int promotion(element board[]){
    for (int i=0;i<=7;i++){
        if (board[i].piece_t==Pion && board[i].color==Noir){
            board[i].piece_t=Dame;
        }
        if (board[(N+1)*N+i].piece_t==Pion && board[(N+1)*N+i].color==Blanc){
            board[(N+1)*N+i].piece_t=Dame;
        }
    }
    return 1;
}

int testTypeCoup(element board[], coup c){
    enum typePiece a=board[c.position_coup].piece_t;

    if (a==Pion && (coupPion(board,c)==1 || ((board[c.position_coup+(N+1)*c.avance_y+c.avance_x].color!=Rien) && abs_v(c.avance_x)==abs_v(c.avance_y) && abs_v(c.avance_x)==1))){
        return 1;
    };
    
    if (a==Dame && coupDame(board,c)==1){
        if (abs_v(c.avance_x)==abs_v(c.avance_y)){
            for (int i=1;i<abs_v(c.avance_x);i++){
                if (board[c.position_coup+sgn(c.avance_y)*(N+1)*i+sgn(c.avance_x)*i].piece_t!=Vide){
                    printf("il y a une piece sur le trajet de la piece a la position %d\n",(c.position_coup+(N+1)*sgn(c.avance_y)*i+sgn(c.avance_x)*i));
                    return 0;
                }
            }
        }
        if (c.avance_x==0){
            for (int i=1;i<abs_v(c.avance_y);i++){
                if (board[c.position_coup+(N+1)*i*sgn(c.avance_y)].piece_t != Vide){
                    printf("il y a une piece sur le trajet de la dame\n");
                    return 0;
                }
            }
        }

        if (c.avance_y==0){
            for (int i=1;i<abs_v(c.avance_x);i++){
                if (board[c.position_coup+i*sgn(c.avance_x)].piece_t!=Vide){
                    printf("il y a une piece sur le trajet de la dame \n");
                    return 0;
                }
            }
        }
        
        return 1;
    };
    
    if (a==Roi && coupRoi(c)==1){
        return 1;
    };
    if (a==Fou && coupFou(c)==1){
        for (int i=1;i<abs_v(c.avance_x);i++){
            if (board[c.position_coup+sgn(c.avance_y)*(N+1)*i+sgn(c.avance_x)*i].piece_t!=Vide){
                printf("il y a une piece sur le trajet de la piece a la position %d\n",(c.position_coup+(N+1)*sgn(c.avance_y)*i+sgn(c.avance_x)*i));
                return 0;
            }
        }
        return 1;
    };
    
    if (a==Cavalier && coupCavalier(c)==1){
        return 1;
    };
    
    if (a==Fou && coupFou(c)==1){
        
        /*on regarde si il y des pieces sur le trajet du fou */
        for (int i=1;i<abs_v(c.avance_x);i++){
            if (board[c.position_coup+sgn(c.avance_y)*(N+1)*i+sgn(c.avance_x)*i].piece_t!=Vide){
                printf("il y a une piece sur le trajet de la piece \n");
                return 0;
            }
        }

        return 1;
    };

    if (a==Tour && coupTour(c)==1){

        /*on regarde si il y a une piece entre la tour et l'endroit ou il veut aller*/
        
        /* cas ou il avance a l'horizontale */
        if (c.avance_x==0){
            for (int i=1;i<c.avance_y;i++){
                if (board[c.position_coup+(N+1)*i].piece_t!=Vide){
                    printf("il y a une piece sur le trajet de la piece \n");
                    return 0;
                }
            }
        }

        /*cas ou il regarde a la verticale*/
        else{
            for (int i=1;i<c.avance_x;i++){
                if (board[c.position_coup+i].piece_t!=Vide){
                    printf("il y a une piece sur le trajet de la piece \n");
                    return 0;
                }
            }
        }
        return 1;
    };
    return 0;
}

int researchRoi(element board[],enum couleur c){
    for (int i=0;i<64;i++){
        if (board[i].piece_t==Roi && board[i].color==c){
            return i;
        }
    }
}

int echec(element board[],enum couleur c){
    
    int posRoi=researchRoi(board,c);
    int x=posRoi%8;
    int y=posRoi/8;
    
    /* on test de voir si il y a une tour ou une dame qui met en echec sur les lignes du Roi*/

    for (int i=0;i<min_abs(x,y);i++){
        if (board[posRoi+(N+1)*(-i)-i].piece_t==Dame || board[posRoi+(N+1)*(-i)-i].piece_t==Fou){
                if (board[posRoi+(N+1)*(-i)-i].color!=c && board[posRoi+(N+1)*(-i)-i].color!=Rien){
                    printf("le roi est en échec par la piece en position : %d \n",posRoi+(N+1)*(-i)-i);
                    return 1;
                }
                else{
                    break;
                }
                
            }
        if (board[posRoi+(N+1)*(-i)-i].piece_t!=Vide && (board[posRoi+(N+1)*(-i)-i].color!=c && board[posRoi+(N+1)*(-i)-i].color!=Rien)){
            break;
        } 
    }

    for (int i=0;i<min_abs(x,(N+1)-y);i++){
        if (board[posRoi+(N+1)*i-i].piece_t==Dame || board[posRoi+(N+1)*i-i].piece_t==Fou){
                if (board[posRoi+(N+1)*i-i].color!=c && board[posRoi+(N+1)*i-i].color!=Rien){
                    printf("le roi est en échec par la piece en position : %d \n",posRoi+(N+1)*i-i);
                    return 1;
                }
                else{
                    break;
                }
                
            }
        if (board[posRoi+(N+1)*i-i].piece_t!=Vide && (board[posRoi+(N+1)*i-i].color!=c && board[posRoi+(N+1)*i-i].color!=Rien)){
            break;
        } 
    }
 
    for (int i=0;i<min_abs((N+1)-x,(N+1)-y);i++){
        if (board[posRoi+(N+1)*i+i].piece_t==Dame || board[posRoi+(N+1)*i+i].piece_t==Fou){
                if (board[posRoi+(N+1)*i+i].color!=c && board[posRoi+(N+1)*i+i].color!=Rien){
                    printf("le roi est en échec par la piece en position : %d \n",posRoi+(N+1)*i+i);
                    return 1;
                }
                else{
                    break;
                }
            }
        if (board[posRoi+(N+1)*i+i].piece_t!=Vide && (board[posRoi+(N+1)*i+i].color!=c && board[posRoi+(N+1)*i+i].color!=Rien)){
            break;
        } 
    }

    for (int i=0;i<min_abs((N+1)-x,y);i++){
        if (board[posRoi+(N+1)*(-i)+i].piece_t==Dame || board[posRoi+(N+1)*(-i)+i].piece_t==Fou){
                if (board[posRoi+(N+1)*(-i)+i].color!=c && board[posRoi+(N+1)*(-i)+i].color!=Rien){
                    printf("le roi est en échec par la piece en position : %d \n",posRoi+(N+1)*(-i)+i);
                    return 1;
                }
                else{
                    break;
                }
                
            }
        if (board[posRoi+(N+1)*(-i)+i].piece_t!=Vide && (board[posRoi+(N+1)*(-i)+i].color!=c && board[posRoi+(N+1)*(-i)+i].color!=Rien)){
            break;
        } 
    }

    /*on regarde les tours*/
    
    for (int i=1;i<x;i++){
    
        if (board[posRoi-i].piece_t==Dame || board[posRoi-i].piece_t==Tour){
                if (board[posRoi-i].color!=c && board[posRoi-i].color!=Rien){
                    printf("le roi est en échec par la piece en position : %d \n",posRoi-i);
                    
                    return 1;
                }
                else{
                    break;
                }
        }
        if (board[posRoi-i].piece_t!=Vide){
            break;
        } 
    }

    for (int i=1;i<(N+1)-x;i++){

        if (board[posRoi+i].piece_t==Dame || board[posRoi+i].piece_t==Tour){
                if (board[posRoi+i].color!=c && board[posRoi+i].color!=Rien){
                    printf("le roi est en échec par la piece en position : %d \n",posRoi+i);
                    return 1;
                }
                else{
                    break;
                }
            }
        if (board[posRoi+i].piece_t!=Vide){
            break;
        } 
    }

    for (int i=1;i<y;i++){

        if (board[posRoi+(N+1)*(-i)].piece_t==Dame || board[posRoi+(N+1)*(-i)].piece_t==Tour){
                if (board[posRoi+(N+1)*(-i)].color!=c && board[posRoi+(N+1)*(-i)].color!=Rien){
                    printf("le roi est en échec par la piece en position : %d \n",posRoi+(N+1)*(-i));
                    return 1;
                }
                else{
                    break;
                }
            }
        if (board[posRoi+(N+1)*(-i)].piece_t!=Vide){
            break;
        } 
    }

    for (int i=1;i<(N+1)-y;i++){

        if (board[posRoi+(N+1)*i].piece_t==Dame || board[posRoi+(N+1)*i].piece_t==Tour){
                if (board[posRoi+(N+1)*i].color!=c && board[posRoi+(N+1)*i].color!=Rien){
                    printf("le roi est en échec par la piece en position : %d \n",posRoi+(N+1)*i);
                    return 1;
                }
                else{
                    break;
                }
            }
        if (board[posRoi+(N+1)*i].piece_t!=Vide){
            break;
        } 
    }
    
    /*regarde si il y a des cavaliers*/

    if ((N+1)-x>1 && (N+1)-y>2){
        if (board[posRoi+(N+1)*2+1].piece_t==Cavalier && board[posRoi+(N+1)*2+1].color!=c){
        return 1;
        }
    }

    if ((N+1)-x>2 && (N+1)-y>1){
        if (board[posRoi+(N+1)*1+2].piece_t==Cavalier && board[posRoi+(N+1)*1+2].color!=c){
        return 1;
        }
    }

    if ((N+1)-x>2 && y>1){
        if (board[posRoi+(N+1)*(-1)+2].piece_t==Cavalier && board[posRoi+(N+1)*(-1)+2].color!=c){
        return 1;
        }
    }

    if ((N+1)-x>1 && y>2){
        if (board[posRoi+(N+1)*(-2)+1].piece_t==Cavalier && board[posRoi+(N+1)*(-2)+1].color!=c){
        return 1;
        }
    }

    if (x>1 && (N+1)-y>2){
        if (board[posRoi+(N+1)*2-1].piece_t==Cavalier && board[posRoi+(N+1)*2-1].color!=c){
        return 1;
        }
    }

    if (x>2 && (N+1)-y>1){
        if (board[posRoi+(N+1)*1-2].piece_t==Cavalier && board[posRoi+(N+1)*1+2].color!=c){
        return 1;
        }
    }
    
    if (x>2 && y>1){
        if (board[posRoi+(N+1)*(-1)-2].piece_t==Cavalier && board[posRoi+(N+1)*(-1)-2].color!=c){
        return 1;
        }
    }
    
    if (x>1 && y>2){
        if (board[posRoi+(N+1)*(-2)-1].piece_t==Cavalier && board[posRoi+(N+1)*(-2)-1].color!=c){
        return 1;
        }
    }
    
    /*on test de voir si il y a des pions qui mettent en echec*/
    
    if (board[posRoi].color==Blanc){
        if (x>0 && x<N+1){
            if (board[posRoi+(N+1)+1].piece_t==Pion && board[posRoi+(N+1)+1].color!=c){
                return 1;
            }
            if (board[posRoi+(N+1)-1].piece_t==Pion && board[posRoi+(N+1)-1].color!=c){
                return 1;
            }
        }   
        if (x==0){
            if (board[posRoi+(N+1)+1].piece_t==Pion && board[posRoi+(N+1)+1].color!=c){
                return 1;
            }
        }
        if (x==(N+1)){
            if (board[posRoi+(N+1)-1].piece_t==Pion && board[posRoi+(N+1)-1].color!=c){
                return 1;
            }
        }
        
    }

    if (board[posRoi].color==Noir){
       if (x>0 && x<N+1){
            if (board[posRoi-(N+1)+1].piece_t==Pion && board[posRoi-(N+1)+1].color!=c){
                return 1;
            }
            if (board[posRoi-(N+1)-1].piece_t==Pion && board[posRoi-(N+1)-1].color!=c){
                return 1;
            }
        } 
        if (x==0){
            if (board[posRoi-(N+1)+1].piece_t==Pion && board[posRoi-(N+1)+1].color!=c){
                return 1;
            }
        }
        if (x==(N+1)){
            if (board[posRoi-(N+1)-1].piece_t==Pion && board[posRoi-(N+1)-1].color!=c){
                return 1;
            }
        }
    }
      
    return 0;

}

int testCoupLegal(element board[],coup c,enum couleur couleur_active){

    /*test si le coup  ne sort par en horizontale*/
    
    if ((0>c.position_coup%8+c.avance_x) || (c.position_coup%8+c.avance_x>N)){
        printf("sort du jeu en x \n");
        return 0;
    }
    
    /*test si le coup  ne sort par en verticale*/
    
    if ((0>(c.position_coup/(N+1))+c.avance_y) || ((c.position_coup/(N+1))+c.avance_y>N)){
        printf("sort du jeu en y \n");
        return 0;
    }
    
    if (testTypeCoup(board,c)==0){
        printf("cette element ne peut pas jouer ca \n");
        return 0;   
    }
    
    if (echec(board,couleur_active)==1){
        printf("Le roi est en échec \n");
    }

    /*test si l'element sur la case n'est pas de la meme couleur */

    if (board[c.position_coup+(N+1)*c.avance_y+c.avance_x].color==board[c.position_coup].color){
        printf("tu ne peux pas aller sur cette case car il y a une piece alliée \n");
        return 0;
    }

    if (board[c.position_coup].color!=couleur_active){
        printf("ce n'est pas a toi de jouer \n");
        return 0;
    }
    
    return 1;
}

int Coup(element board[],coup c,enum couleur *couleur_active){
    if (testCoupLegal(board,c,*couleur_active)==1){
        board[c.position_coup+(N+1)*c.avance_y+c.avance_x].piece_t=board[c.position_coup].piece_t;
        board[c.position_coup+(N+1)*c.avance_y+c.avance_x].color=board[c.position_coup].color;
        board[c.position_coup].piece_t=Vide;
        board[c.position_coup].color=Rien;
        if (*couleur_active==Noir){  
            *couleur_active=Blanc;
        }
        else {
            *couleur_active=Noir;
        }
    }
    else {
        printf("le %d ne peut pas effectuer ce coup \n",board[c.position_coup].piece_t);
    }
    promotion(board);
    return 1;
}

