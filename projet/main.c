/**
 * \file main.c
 * \brief Programme principal initial du niveau 1
 * \author Mathieu Constant
 * \version 1.0
 * \date 18 mars 2020
 */

#include "sdl2-light.h"


/**
 * \brief Largeur de l'écran de jeu
 */
#define SCREEN_WIDTH 300

/**
 * \brief Hauteur de l'écran de jeu
 */
#define SCREEN_HEIGHT 480

/**
 * \brief Vitesse du missile
 */
#define MISSLE_SPEED 10

/**
 * \brief Vitesse de mouvement du sprite
 */
#define VITESSE 5

/**
 * \brief Vitesse de mouvement d'ennemi'
 */
#define ENEMY_SPEED 2

/**
 * \brief Taille d'un vaisseau
 */

#define SHIP_SIZE 32

/**
 * \brief Distance entre le missile et le vaisseau 
 */

#define DISTANCE 1.7

/**
 * \brief Taille du missile
*/

#define MISSILE_SIZE 8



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
    sprite_t ennemi; /*!< champ qui correspond au vaisseau */
    sprite_t missile; /*!< champ qui correspond au missile */
    int gameover; /*!< Champ indiquant si l'on est à la fin du jeu */

};

/**
 * \brief Type qui correspond aux données du monde
 */

typedef struct world_s world_t;



/**
*@brief la fonction qui initialise le sprite avec les paramètres de position et sa vitesse de mouvement
*\param sprite un sprite  
*\param x l'abscisse
*\param y l'ordonée
*\param w width
*\param h height
*\param v vitesse de mouvement
*\param is_visible qui gère la visibilité d'un sprite
*/
void init_sprite(sprite_t *sprite, int x, int y, int w, int h, int v){
    sprite->x = x;
    sprite->y = y;
    sprite->w = w;
    sprite->h = h;
    sprite->vitesse = v;
    sprite->is_visible = 1;
   
}

/**
 * \brief La fonction qui affiche un sprite
 * \param sprite un champ
 */
void set_visible(sprite_t* sprite){
    sprite->is_visible = 1;
 }

 /**
 * \brief La fonction qui masque un sprite
 * \param sprite un champ
 */
void set_invisible(sprite_t* sprite){
    sprite->is_visible = 0;
 }


/**
*\brief foction qui gère l'affichage du sprite
*l'abscisse, l'ordonée , largeur et hauteur
*\param sprite qui est la vaisseau  
*/
void print_sprite(sprite_t *sprite){
    printf("l'abscisse de sprite est %d et l'ordonée est %d \n",sprite->x,sprite->y);
    printf("l'hauteur du sprite est %d et la largeur du sprite est %d \n",sprite->h,sprite->w);
    printf("la vitesse du sprite est %d \n", sprite->vitesse);
    printf("\n");

}

/**
 * \brief La fonction initialise les données du monde du jeu
 * \param world les données du monde
 */


void init_data(world_t * world){
    init_sprite( &(world->vaisseau) ,SCREEN_WIDTH/2 - SHIP_SIZE/2,SCREEN_HEIGHT - SHIP_SIZE -SHIP_SIZE/2 , SHIP_SIZE,SHIP_SIZE, 0 );
    print_sprite(&(world->vaisseau));
    init_sprite(&(world->ennemi),SCREEN_WIDTH/2 - SHIP_SIZE/2,SCREEN_HEIGHT - SCREEN_HEIGHT + SHIP_SIZE - SHIP_SIZE/2,SHIP_SIZE,SHIP_SIZE,ENEMY_SPEED);
    print_sprite(&(world->ennemi));
    init_sprite( &(world->missile) ,SCREEN_WIDTH/2 - MISSILE_SIZE/2,SCREEN_HEIGHT - (DISTANCE * SHIP_SIZE) - MISSILE_SIZE/2 , MISSILE_SIZE,MISSILE_SIZE, MISSLE_SPEED) ;
    print_sprite(&(world->missile));
    set_invisible(&(world->missile));
    

    world->gameover = 0;
    
}



/**
 * \brief La fonction nettoie les données du monde
 * \param world les données du monde
 */


void clean_data(world_t *world){
    /* utile uniquement si vous avez fait de l'allocation dynamique (malloc); la fonction ici doit permettre de libérer la mémoire (free) */
    
}



/**
 * \brief La fonction indique si le jeu est fini en fonction des données du monde
 * \param world les données du monde
 * \return 1 si le jeu est fini, 0 sinon
 */

int is_game_over(world_t *world){
    return world->gameover;
}



/**
 * \brief La fonction met à jour les données en tenant compte de la physique du monde
 * \param les données du monde
 */

void update_data(world_t *world){
    /* Déplacement de l'ennemi */
    world->ennemi.y = world->ennemi.y + ENEMY_SPEED;
    print_sprite(&(world->ennemi));

    /*Deplacement du missile*/
    world->missile.y = world->missile.y - MISSLE_SPEED;
    print_sprite(&(world->missile));
}



/**
 * \brief La fonction gère les évènements ayant eu lieu et qui n'ont pas encore été traités
 * \param event paramètre qui contient les événements
 * \param world les données du monde
 */

void handle_events(SDL_Event *event,world_t *world){
    Uint8 *keystates;
    while( SDL_PollEvent( event ) ) {
        
        //Si l'utilisateur a cliqué sur le X de la fenêtre
        if( event->type == SDL_QUIT ) {
            //On indique la fin du jeu
            world->gameover = 1;
        }
       
        //si une touche est appuyée
        if(event->type == SDL_KEYDOWN){
            //si la touche appuyée est 'D'
            if(event->key.keysym.sym == SDLK_d){
                printf("La touche D est appuyée\n");
            }
        }
        if(event->key.keysym.sym == SDLK_LEFT && (world->vaisseau.x - 6) > 0){
            printf("Déplacement vers la gauche\n");
            world->vaisseau.x = world->vaisseau.x - VITESSE;
            print_sprite(&(world->vaisseau));
            }
        if(event->key.keysym.sym == SDLK_RIGHT && ((SCREEN_WIDTH - 36) - world->vaisseau.x ) > 0){
            printf("Déplacement vers le droite\n");
            world->vaisseau.x = world->vaisseau.x  + VITESSE;
            print_sprite(&(world->vaisseau));
        }
        if(event->key.keysym.sym == SDLK_SPACE){
            printf("Affichage du missile\n");
            world->missile.x =  world->vaisseau.x + SHIP_SIZE/2 - MISSILE_SIZE/2 ;
            world->missile.y = world->vaisseau.y - SHIP_SIZE/2 ;
            world->missile.is_visible = 1;
            print_sprite(&(world->missile));
        }
        if(event->key.keysym.sym == SDLK_ESCAPE){
            printf("Esc appuyé, FIN DU JEU\n");
            world->gameover = 1;
        }


    }
}


/**
 * \brief La fonction nettoie les textures
 * \param textures les textures
*/

void clean_textures(textures_t *textures){
    clean_texture(textures->background);
    clean_texture(textures->vaisseau);
    clean_texture(textures->ennemi);
    clean_texture(textures->missile);
}



/**
 * \brief La fonction initialise les texures
 * \param screen la surface correspondant à l'écran de jeu
 * \param textures les textures du jeu
*/

void  init_textures(SDL_Renderer *renderer, textures_t *textures){
    textures->background = load_image( "ressources/space-background.bmp",renderer);
    textures->vaisseau = load_image( "ressources/spaceship.bmp",renderer);
    textures->ennemi = load_image( "ressources/enemy.bmp",renderer);
    textures->missile = load_image( "ressources/missile.bmp",renderer);
    
}


/**
 * \brief La fonction applique la texture du fond sur le renderer lié à l'écran de jeu
 * \param renderer le renderer
 * \param textures les textures du jeu
*/

void apply_background(SDL_Renderer *renderer, textures_t *textures){
    if(textures->background != NULL){
      apply_texture(textures->background, renderer, 0, 0);
    }
}

/**
*\brief fonction qui applique la texture texture associée au sprite sprite sur le renderer renderer à la position indiquée dans le sprite
*\param renderer 
*\param texture
*\param sprite le vaisseau
*/
void apply_sprite(SDL_Renderer *renderer, SDL_Texture *texture, sprite_t *sprite){
    if (sprite->is_visible){
        apply_texture(texture,renderer,sprite->x,sprite->y);
    }
}




/**
 * \brief La fonction rafraichit l'écran en fonction de l'état des données du monde
 * \param renderer la surface de l'écran de jeu
 * \param world les données du monde
 * \param textures les textures
 */

void refresh_graphics(SDL_Renderer *renderer, world_t *world,textures_t *textures){
    
    //on vide le renderer
    clear_renderer(renderer);
    
    //application des textures dans le renderer
    apply_background(renderer, textures);
    
    //affichage du vaisseau
    apply_sprite(renderer,textures->vaisseau,&(world->vaisseau));

    //affichage d'ennemi
    apply_sprite(renderer,textures->ennemi,&(world->ennemi));

     //affichage du missile
    apply_sprite(renderer,textures->missile,&(world->missile));
    
    // on met à jour l'écran
    update_screen(renderer);
}



/**
* \brief fonction qui nettoie le jeu: nettoyage de la partie graphique (SDL), nettoyage des textures, nettoyage des données
* \param window la fenêtre du jeu
* \param renderer le renderer
* \param textures les textures
* \param world le monde
*/

void clean(SDL_Window *window, SDL_Renderer * renderer, textures_t *textures, world_t * world){
    clean_data(world);
    clean_textures(textures);
    clean_sdl(renderer,window);
}



/**
 * \brief fonction qui initialise le jeu: initialisation de la partie graphique (SDL), chargement des textures, initialisation des données
 * \param window la fenêtre du jeu
 * \param renderer le renderer
 * \param textures les textures
 * \param wordl le monde
 */

void init(SDL_Window **window, SDL_Renderer ** renderer, textures_t *textures, world_t * world){
    init_sdl(window,renderer,SCREEN_WIDTH, SCREEN_HEIGHT);
    init_data(world);
    init_textures(*renderer,textures);
}


/**
 *  \brief programme principal qui implémente la boucle du jeu
 */


int main( int argc, char* args[] )
{
    SDL_Event event;
    world_t world;
    textures_t textures;
    SDL_Renderer *renderer;
    SDL_Window *window;

    //initialisation du jeu
    init(&window,&renderer,&textures,&world);
    
    while(!is_game_over(&world)){ //tant que le jeu n'est pas fini
        
        //gestion des évènements
        handle_events(&event,&world);
        
        //mise à jour des données liée à la physique du monde
        update_data(&world);
        
        //rafraichissement de l'écran
        refresh_graphics(renderer,&world,&textures);
        
        // pause de 10 ms pour controler la vitesse de rafraichissement
        pause(10);
    }
    
    //nettoyage final
    clean(window,renderer,&textures,&world);
    
    
    return 0;
}
