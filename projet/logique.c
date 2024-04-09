/**
 * \file logique.c
 * \brief Programme contenant la partie logique du jeu
 * \author TABE Manuel
 * \version 1.0
 * \date 09 avril 2024
 */

 #include "logique.h"
 #include "graphique.h"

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
