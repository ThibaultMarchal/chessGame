# include <stdio.h>
#include <stdlib.h>
#include "../inc/graphique.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include "../inc/specification.h"
#define WINDOW_WIDTH 400
#define WINDOW_HEIGHT 400


SDL_Texture* loadTexture(const char* path,SDL_Renderer* renderer){

    SDL_Texture* newTexture=NULL;
    SDL_Surface* loadedSurface=IMG_Load(path);
    
    if (loadedSurface == NULL) {
        fprintf(stderr, "ERREUR: Impossible de charger l'image %s! SDL_image Error: %s\n", path, IMG_GetError());
        return NULL; // Retourne NULL si le chargement échoue
    }

    newTexture = SDL_CreateTextureFromSurface(renderer, loadedSurface);
    
    if (newTexture == NULL) {
        fprintf(stderr, "ERREUR: Impossible de créer la texture a partir de %s! SDL Error: %s\n", path, SDL_GetError());
    }
    
    SDL_FreeSurface(loadedSurface);
    return newTexture;
}

ChessAssets load_all_pieces(SDL_Renderer *renderer) {
    ChessAssets assets;

    // Chargement des blancs
    assets.blanc.pion     = loadTexture("images/pion_blanc.png", renderer);
    assets.blanc.tour     = loadTexture("images/tour_blanc.png", renderer);
    assets.blanc.cavalier = loadTexture("images/cavalier_blanc.png", renderer);
    assets.blanc.fou      = loadTexture("images/fou_blanc.png", renderer);
    assets.blanc.dame     = loadTexture("images/dame_blanc.png", renderer);
    assets.blanc.roi      = loadTexture("images/roi_blanc.png", renderer);

    // Chargement des noirs
    assets.noir.pion     = loadTexture("images/pion_noir.png", renderer);
    assets.noir.tour     = loadTexture("images/tour_noir.png", renderer);
    assets.noir.cavalier = loadTexture("images/cavalier_noir.png", renderer);
    assets.noir.fou      = loadTexture("images/fou_noir.png", renderer);
    assets.noir.dame     = loadTexture("images/dame_noir.png", renderer);
    assets.noir.roi      = loadTexture("images/roi_noir.png", renderer);

    return assets;
}

int initialize_window(SDL_Window**window,SDL_Renderer**renderer){
    
    *window = SDL_CreateWindow(
        "Jeu d'Echecs C-SDL2",          // Titre de la fenêtre
        SDL_WINDOWPOS_CENTERED,         // Position X (centrée)
        SDL_WINDOWPOS_CENTERED,         // Position Y (centrée)
        WINDOW_WIDTH,                   // Largeur
        WINDOW_HEIGHT,                  // Hauteur
        SDL_WINDOW_SHOWN                // Options (afficher la fenêtre)
    );

    
    *renderer = SDL_CreateRenderer(
        *window,         // Fenêtre cible
        -1,             // Index du pilote de rendu (-1 pour le premier disponible)
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC // Optimisations (Accélération matérielle + Synchronisation verticale)
    );    
}

void load_render(SDL_Renderer *renderer,element board[],ChessAssets assets, SDL_Texture *backgroundTexture){
        
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); 
    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer, backgroundTexture, NULL, NULL);
    
    for (int i=0;i<64;i++){
        SDL_Rect destRect = {
                    .x =((i%8)*WINDOW_HEIGHT/8),
                    .y =((i/8)*WINDOW_HEIGHT/8) ,
                    .w = WINDOW_HEIGHT/8,
                    .h = WINDOW_WIDTH/8
        };
        if ((board[i]).piece_t!=Vide){
            if ((board[i]).color==Blanc){
                if ((board[i]).piece_t==Pion){
                    SDL_RenderCopy(renderer, assets.blanc.pion, NULL, &destRect);
                }
                if ((board[i]).piece_t==Fou){ 
                    SDL_RenderCopy(renderer, assets.blanc.fou, NULL, &destRect);
                }
                if ((board[i]).piece_t==Cavalier){ 
                    SDL_RenderCopy(renderer, assets.blanc.cavalier, NULL, &destRect);
                }
                if ((board[i]).piece_t==Tour){ 
                    SDL_RenderCopy(renderer, assets.blanc.tour, NULL, &destRect);
                }
                if ((board[i]).piece_t==Roi){ 
                    SDL_RenderCopy(renderer, assets.blanc.roi, NULL, &destRect);
                }
                if ((board[i]).piece_t==Dame){ 
                    SDL_RenderCopy(renderer, assets.blanc.dame, NULL, &destRect);
                }
            }

        if ((board[i]).color==Noir){
            if ((board[i]).piece_t==Pion){
                    SDL_RenderCopy(renderer, assets.noir.pion, NULL, &destRect);
                }
                if ((board[i]).piece_t==Fou){ 
                    SDL_RenderCopy(renderer, assets.noir.fou, NULL, &destRect);
                }
                if ((board[i]).piece_t==Cavalier){ 
                    SDL_RenderCopy(renderer, assets.noir.cavalier, NULL, &destRect);
                }
                if ((board[i]).piece_t==Tour){ 
                    SDL_RenderCopy(renderer, assets.noir.tour, NULL, &destRect);
                }
                if ((board[i]).piece_t==Roi){ 
                    SDL_RenderCopy(renderer, assets.noir.roi, NULL, &destRect);
                }
                if ((board[i]).piece_t==Dame){ 
                    SDL_RenderCopy(renderer, assets.noir.dame, NULL, &destRect);
                }
            }
        }
    };

    SDL_RenderPresent(renderer);
}

void free_assets(ChessAssets assets) {
    // Blancs
    SDL_DestroyTexture(assets.blanc.pion);
    SDL_DestroyTexture(assets.blanc.tour);
    SDL_DestroyTexture(assets.blanc.cavalier);
    SDL_DestroyTexture(assets.blanc.fou);
    SDL_DestroyTexture(assets.blanc.dame);
    SDL_DestroyTexture(assets.blanc.roi);
    // Noirs
    SDL_DestroyTexture(assets.noir.pion);
    SDL_DestroyTexture(assets.noir.tour);
    SDL_DestroyTexture(assets.noir.cavalier);
    SDL_DestroyTexture(assets.noir.fou);
    SDL_DestroyTexture(assets.noir.dame);
    SDL_DestroyTexture(assets.noir.roi);
}

void handle_events(int *x,int*y,int*click) {
    SDL_Event event;

    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            exit(0); // Fermeture propre
        }
        if (event.type==SDL_MOUSEBUTTONDOWN){
                // Logique pour les clics de souris
                if (event.button.button == SDL_BUTTON_LEFT) {
                    int mouse_x = event.button.x;
                    int mouse_y = event.button.y;
                    *x=mouse_x/(WINDOW_WIDTH/8);
                    *y=mouse_y/(WINDOW_HEIGHT/8);
                    *click=1;
                    // Ici, vous détermineriez quelle case d'échecs a été cliquée
                    printf("Clic a (%d, %d)\n", *x, *y);
                    // update_game_state(state, mouse_x, mouse_y); // Appel à la logique
                }
                break;
        }
    }
}