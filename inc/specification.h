#ifndef FICHIER_SPECIFICATION_H
#define FICHIER_SPECIFICATION_H
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>


enum typePiece{Vide,Pion,Dame,Roi,Cavalier,Fou,Tour};
enum couleur{Rien,Blanc,Noir};

struct Element {
    enum typePiece piece_t;
    enum couleur color;
};

struct Coup {
    int position_coup;
    int avance_x;
    int avance_y;
};



typedef struct Element element; 
typedef struct Coup coup;

/* fonction qui initialise l'échequier */

void init_board(element board[]);

/*affichage du tableau*/

void affichage_board(element board[]);

/* fonction qui renvoie la valeur absolue de a  */

int abs_v(int a);
int sgn(int a);
int min_abs(int a,int b);
/* fonctions  qui renvoie 1 si le coup est légal 
(ie l'element choisit peut effectuer ce mouvement )*/

int coupPion(element board[],coup c); 
int coupDame(element board[],coup c);
int coupRoi(coup c);
int coupFou(coup c);
int coupTour(coup c);
int coupCavalier(coup c);
int promotion(element board[]);

/* regarde si le coup est légal et fait le coup */

int testTypeCoup(element board[], coup c);
int testCoupLegal(element board[],coup c,enum couleur couleur_active);
int Coup(element board[],coup c,enum couleur *couleur_active);

/*afficher l'echequier*/
void affichage_board(element board[]);
#endif