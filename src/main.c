#include <stdio.h>
#include <stdlib.h>
#include "../inc/specification.h"
#include "../inc/graphique.h"


int main(){
    element board[64];
    init_board(board); 

    ChessAssets assets;
    ChessAssets * ptrAssets=&assets;
    
    SDL_Window *window=NULL;
    SDL_Renderer *renderer = NULL;
    initialize_window(&window,&renderer);
    assets=load_all_pieces(renderer);
    SDL_Texture *backgroundTexture=loadTexture("images/plateau.png",renderer);


    int a=1;
    coup c;
    while(a!=0){
        coup*ptr=&c;
        load_render(renderer,board,assets,backgroundTexture);
        int x=0;
        int y=0;
        int xd=0;
        int yd=0;
        int click=0;
        while (click==0){
            handle_events(&x,&y,&click);
            SDL_Delay(10);

        }
        c.position_coup=y*8+x;
        click=0;
        while (click==0){
            handle_events(&xd,&yd,&click);
            SDL_Delay(10);

        }
        c.avance_x=xd-x;
        c.avance_y=yd-y;
        Coup(board,c);
        printf("%d %d \n",xd-x,yd-y);
    }
    
   return 0;
}
