/**
 * \file graphique.h
 * \brief Programme contenant l'en tête de la partie graphique du jeu
 * \author TABE Manuel
 * \version 1.0
 * \date 09 avril 2024
 */

#include "sdl2-light.h"
#include "data.h"
#include "logique.h"
#ifndef GRAPHIQUE_H
#define GRAPHIQUE_H

 /**
 * \brief Représentation pour stocker les textures nécessaires à l'affichage graphique
*/

struct textures_s{
    SDL_Texture* background; /*!< Texture liée à l'image du fond de l'écran. */
    SDL_Texture* vaisseau; /*!< Texture liée a l'image du vaisseau */
    SDL_Texture* ennemi; /*!< Texture liée a l'image d'ennemi */
    SDL_Texture* missile; /*!< Texture liée a l'image du missile*/
};


/**
 * \brief Type qui correspond aux textures du jeu
*/
 
typedef struct textures_s textures_t;


#endif // GRAPHIQUE_H