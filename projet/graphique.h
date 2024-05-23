/**
 * \file graphique.h
 * \brief Programme contenant l'en tête de la partie graphique du jeu
 * \author TABE Manuel
 * \version 1.0
 * \date 09 avril 2024
 */

#include "sdl2-light.h"
#include "sdl2-ttf-light.h"
#include "data.h"

#ifndef GRAPHIQUE_H
#define GRAPHIQUE_H

 /**
 * \brief Représentation pour stocker les textures nécessaires à l'affichage graphique
*/

struct textures_s{
    SDL_Texture* background; /*!< Texture liée à l'image du fond de l'écran. */
    SDL_Texture* explosion; /*!< Texture liée à l'explosion. */
    SDL_Texture* welcome_background; /*!< Texture liée à l'image du fond de l'écran. */
    SDL_Texture* vaisseau; /*!< Texture liée a l'image du vaisseau */
    SDL_Texture* ennemi; /*!< Texture liée a l'image d'ennemi */
    SDL_Texture* missile; /*!< Texture liée a l'image du missile*/
    TTF_Font* font;
};


/**
 * \brief Type qui correspond aux textures du jeu
*/
 
typedef struct textures_s textures_t;

#include "logique.h"


void clean_textures(textures_t *textures);
void  init_textures(SDL_Renderer *renderer, textures_t *textures);
void apply_background(SDL_Renderer *renderer, textures_t *textures);
void apply_message(SDL_Renderer *renderer, TTF_Font *font, world_t * world);
void apply_sprite(SDL_Renderer *renderer, SDL_Texture *texture, sprite_t *sprite);
void display_welcome(SDL_Renderer *renderer, textures_t *textures, int y_position) ;
void animate_welcome(SDL_Renderer *renderer, textures_t *textures) ;
void apply_enemies(SDL_Renderer *renderer, SDL_Texture *texture, world_t * world);
void trigger_explosion(SDL_Renderer *renderer, int x, int y, textures_t *textures) ;
void refresh_graphics(SDL_Renderer *renderer, world_t *world, textures_t *textures, int is_welcome_page, int y_position);
void clean(SDL_Window *window, SDL_Renderer * renderer, textures_t *textures, world_t * world);
void init(SDL_Window **window, SDL_Renderer ** renderer, textures_t *textures, world_t * world);


#endif // GRAPHIQUE_H