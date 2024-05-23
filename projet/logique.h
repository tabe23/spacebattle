/**
 * \file logique.h
 * \brief Programme contenant l'en tête de la partie logique du jeu
 * \author TABE Manuel
 * \version 1.0
 * \date 09 avril 2024
 */

 #ifndef LOGIQUE_H
 #define LOGIQUE_H

 #include "sdl2-light.h"
  #include "sdl2-ttf-light.h"
 #include "data.h"
 #include <stdbool.h>
 //#include "graphique.h"

 // Forward declaration of textures_t
typedef struct textures_s textures_t;


/**
 *@brief Répresentation pour stocker un vaisseau
*/
struct sprite_s{
    int x; /*!< abscisee */
    int y; /*!< ordonée */
    int h; /*!< height */
    int w; /*!< width */
    int vitesse; /* vitesse verticale*/
    int is_visible; /* visibilité*/
};

/**
 *\brief Type qui correspond au données d'un sprite du jeu
*/
typedef struct sprite_s sprite_t;

/**
 * \brief Représentation du monde du jeu
*/

struct world_s{
    sprite_t vaisseau; /*!< champ qui correspond au vaisseau */
    //sprite_t ennemi; /*!< champ qui correspond au vaisseau */
    sprite_t missile; /*!< champ qui correspond au missile */
    sprite_t enemies[NB_ENEMIES]; /*!< tableau de enemies */
    int score; /*!< champ qui determine le score du joueur et mettre à jour effectivement*/
    int etat_partie; /*!< champ qui correspond à l'état du partie*/
  int cpt_outgone; /*!<champ qui comptent le nombre d'ennemi qui sont sortis de l'écran*/
    int level; /*Champs qui correspond au niveau du jeu*/
    int gameover; /*!< Champ indiquant si l'on est à la fin du jeu */

};

/**
 * \brief Type qui correspond aux données du monde
 */

typedef struct world_s world_t;

void init_sprite(sprite_t *sprite, int x, int y, int w, int h, int v);
void set_visible(sprite_t* sprite);
void set_invisible(sprite_t* sprite);
void print_sprite(sprite_t *sprite);
void init_data(world_t * world);
void depassement_gauche(sprite_t* sprite);
void depassement_gauche_enemies(world_t* world);
void depassement_bas_ennemi(sprite_t* sprite);
void depassement_droite(sprite_t* sprite);
void depassement_bas_enemies(world_t* world, sprite_t * sprite);
void depassement_droite_enemies(world_t* world);
int cpt_depassement_bas(world_t* world);
void collision(world_t* world, textures_t *textures, SDL_Renderer *renderer);
int sprites_collide(sprite_t *sp2, sprite_t *sp1);
void handle_sprites_collision(sprite_t *sp1, sprite_t *sp2);
int compteur_score(world_t * world);
int cpt_enemies_visible_dans_ecran(world_t* world);
int cpt_enemies_invisible(world_t* world);
int cpt_enemies_dans_ecran(world_t* world);
bool handle_sprites_collision_bool(sprite_t *sp1, sprite_t *sp2);
bool cpt_enemies_dans_ecran_bool(sprite_t * sprite);
void compute_game(world_t* world);
void clean_data(world_t *world);
int is_game_over(world_t *world);
void update_data(world_t *world, textures_t *textures, SDL_Renderer *renderer);
void handle_events(SDL_Event *event,world_t *world);
void init_enemies(world_t *world);
void update_enemies(world_t* world);





 #endif //LOGIQUE_H
