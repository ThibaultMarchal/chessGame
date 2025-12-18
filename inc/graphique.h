#ifndef GRAPHIQUE_H
#define GRAPHIQUE_H
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include "../inc/specification.h"


typedef struct {
    SDL_Texture *pion;
    SDL_Texture *tour;
    SDL_Texture *cavalier;
    SDL_Texture *fou;
    SDL_Texture *dame;
    SDL_Texture *roi;
} PieceTextures;

typedef struct {
    PieceTextures blanc;
    PieceTextures noir;
} ChessAssets;

SDL_Texture* loadTexture(const char* path,SDL_Renderer* renderer);
ChessAssets load_all_pieces(SDL_Renderer *renderer);
int initialize_window(SDL_Window**window,SDL_Renderer**renderer);
void load_render(SDL_Renderer *renderer,element board[],ChessAssets assets, SDL_Texture *backgroundTexture);
void handle_events(int *x,int*y,int*click);
#endif