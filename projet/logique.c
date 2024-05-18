/**
 * \file logique.c
 * \brief Programme contenant la partie logique du jeu
 * \author TABE Manuel
 * \version 1.0
 * \date 09 avril 2024
 */

 #include "logique.h"
 #include "graphique.h"
 #include <math.h>
 #include <time.h>
 #include <stdlib.h>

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
*\brief fonction qui initialise les ennemis
*\param world les données du monde
*/
void init_enemies(world_t *world){
    srand(time(NULL));
    for (int i=0; i < NB_ENEMIES;i++){
        init_sprite(&(world->enemies[i]),rand() % ((SCREEN_WIDTH - SHIP_SIZE/2)- SHIP_SIZE/2) + SHIP_SIZE/2,-SHIP_SIZE/2 - i * VERTICAL_DIST,SHIP_SIZE,SHIP_SIZE,ENEMY_SPEED);
       
    }
}


/**
 * \brief La fonction initialise les données du monde du jeu
 * \param world les données du monde
 */

void init_data(world_t * world){
    init_sprite( &(world->vaisseau) ,SCREEN_WIDTH/2 - SHIP_SIZE/2,SCREEN_HEIGHT - SHIP_SIZE -SHIP_SIZE/2 , SHIP_SIZE,SHIP_SIZE, 0 );
    //print_sprite(&(world->vaisseau));
    //init_sprite(&(world->ennemi),SCREEN_WIDTH/2 - SHIP_SIZE/2,SCREEN_HEIGHT - SCREEN_HEIGHT + SHIP_SIZE - SHIP_SIZE/2,SHIP_SIZE,SHIP_SIZE,ENEMY_SPEED);
    //print_sprite(&(world->ennemi));
    init_sprite( &(world->missile) ,SCREEN_WIDTH/2 - MISSILE_SIZE/2,SCREEN_HEIGHT - (DISTANCE * SHIP_SIZE) - MISSILE_SIZE/2 , MISSILE_SIZE,MISSILE_SIZE, MISSLE_SPEED) ;
    //print_sprite(&(world->missile));
    set_invisible(&(world->missile));
    init_enemies(world);
    world->score= 0;
    world->etat_partie =0;
    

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
*\brief fonction qui gère les dépassements de limites de lécran à gauche
*\param sprite un sprite donné
*/
void depassement_gauche(sprite_t* sprite){
    if (sprite->x < 0){
        sprite->x = 0;
    }
}

/**
*\brief fonction qui gère les dépassements de limites de lécran à droite
*\param sprite un sprite donné
*/
void depassement_droite(sprite_t* sprite){
    if (sprite->x > SCREEN_WIDTH - SHIP_SIZE){
        sprite->x = SCREEN_WIDTH - SHIP_SIZE;
    }
}

/**
*\brief fonction qui gère les dépassements de limites d'ennemi lécran en bas
*\param sprite un sprite donné
*/
void depassement_bas_ennemi(sprite_t* sprite){
    if (sprite->y > SCREEN_HEIGHT - SHIP_SIZE){
        sprite->y = 0;
    }
}

/**
*\brief fonction qui gère les collions entre deux sprites
*\param sp2 la deuxieme sprite
*\param sp1 le premier sprite
*\return 1 en cas de collision et 0 sinon 
*/
int sprites_collide(sprite_t *sp2, sprite_t *sp1){
    int a = (sp1->x - sp2->x) * (sp1->x - sp2->x) ;
    int b = (sp1->y - sp2->y) * (sp1->y - sp2->y) ;
    int c = (sp1->h + sp2->h)/2;
    if (sqrt(a + b) <= c ){
        return 1;
    }
    return 0;
}

/**
*\brief fonction qui annule les vitesses de deux sprites si ils sont visibles et en collision
*\param sp1 le premier sprite
*\param sp2 la deuxieme sprite
*/
void handle_sprites_collision(sprite_t *sp1, sprite_t *sp2){
    if (sp1->is_visible == 1 && sp2->is_visible == 1 && sprites_collide(sp1,sp2)){
        sp1->is_visible = 0;
        sp2->is_visible = 0;
    }
}

/**
*\brief fonction qui mettra à jour la position des ennemis 
*\param tab un tableau de sprites
*/
void update_enemies(world_t* world){
    for (int i = 0; i < NB_ENEMIES; i++){
        world->enemies[i].y = world->enemies[i].y + ENEMY_SPEED;
    }
}

/**
*\brief fonction qui gère les dépassements de limites de lécran à gauche d'enemies
*\param world les données du monde
*/
void depassement_gauche_enemies(world_t* world){
    for (int i = 0; i < NB_ENEMIES; i++){
        if (world->enemies[i].x < 0){
            world->enemies[i].x  = 0;
        }
    }
}

/**
*\brief fonction qui gère les dépassements de limites de lécran à droite d'enemies
*\param world les données du monde
*/
void depassement_droite_enemies(world_t* world){
    for (int i = 0; i < NB_ENEMIES; i++){
        if (world->enemies[i].x  > SCREEN_WIDTH - SHIP_SIZE){
            world->enemies[i].x  = SCREEN_WIDTH - SHIP_SIZE;
        }
    }
}

/**
*\brief fonction qui gère les dépassements de limites d'enemies du lécran en bas
*\param world les données du monde
*/
void depassement_bas_enemies(world_t* world, sprite_t * sprite){
        if (sprite->y > SCREEN_HEIGHT - SHIP_SIZE && sprite->is_visible == 1){
            sprite->is_visible = 0;
        }
    
}

/**
*\brief fonction qui compte les dépassements de limites d'enemies du lécran en bas
*\param world les données du monde
*/
int cpt_depassement_bas(world_t* world){
    int cpt = 0;
    for(int i = 0; i < NB_ENEMIES; i++){
        if (world->enemies[i].y > SCREEN_HEIGHT - SHIP_SIZE ){
           cpt ++;
        }
    }
    //printf("nombre enemies depasse ecran est %d\n",cpt);
   return cpt;
}

/**
*\brief fonction qui compte le nombre d'enemies invisible
*\param world les données du monde
*/
int cpt_enemies_invisible(world_t* world){
    int cpt = 0;
    for(int i = 0; i < NB_ENEMIES; i++){
        if(world->enemies[i].is_visible == 0){
            cpt ++;
        }
    }
    return cpt;
}

/**
*\brief fonction qui compte le nombre d'enemies invisible et visble dans l'ecran actuel du jeu
*\param world les données du monde
*/
int cpt_enemies_dans_ecran(world_t* world){
    int cpt = 0;
    for(int i = 0; i < NB_ENEMIES; i++){
        if(world->enemies[i].y > 0 ){
            cpt ++;
        }
    }
    //printf("nombre enemies dans ecran est %d\n",cpt);
    return cpt;
}

/**
*\brief fonction qui compte le nombre d'enemies invisible  dans l'ecran actuel du jeu
*\param world les données du monde
*/
int cpt_enemies_visible_dans_ecran(world_t* world){
    int cpt = 0;
    for(int i = 0; i < NB_ENEMIES; i++){
        if(world->enemies[i].y > 0  && world->enemies[i].is_visible == 1){
            cpt ++;
        }
    }
    //printf("nombre enemies dans ecran est %d\n",cpt);
    return cpt;
}

/**
*\brief fonction bool d'enemies dand l'ecran
*\param world les données du monde
*/
bool cpt_enemies_dans_ecran_bool(sprite_t * sprite){
    if(sprite->y > 0 && sprite->y < SCREEN_HEIGHT){
        return 1;
    }
    else{
        return 0;
    }
}

/**
*\brief fonction bool de handle sprite
*\param sp1 le premier sprite
*\param sp2 la deuxieme sprite
*/
bool handle_sprites_collision_bool(sprite_t *sp1, sprite_t *sp2){
    if (sp1->is_visible == 1 && sp2->is_visible == 1 && sprites_collide(sp1,sp2)){
        sp1->is_visible = 0;
        sp2->is_visible = 0;
        return 1;
    }
    else{
        return 0;
    }
}

/**
*\brief fonction qui compte le score du joueur
*\param world les données du monde
*/

int compteur_score(world_t * world){
    int cpt;
    int a = cpt_enemies_dans_ecran(world);
    int b = cpt_enemies_visible_dans_ecran(world);
    cpt = a-b;
    //printf("your main score is %d\n",cpt);
    return cpt - 1;
}



/**
*\brief fonction qui gère la collision entre vaisseau,enemies et missile
*\param world les données du monde
*/
void collision(world_t* world){
    for (int i = 0; i < NB_ENEMIES; i++){
        /*collision de sprites entre enemies et vaisseau*/
        sprites_collide(&(world->vaisseau), &world->enemies[i]);

        /*gerer la collision entre enemies et vaisseau*/
        handle_sprites_collision(&(world->vaisseau), &world->enemies[i]);
        

        /*collision de sprites entre enemies et missile*/
        sprites_collide(&(world->missile), &world->enemies[i]);

        /*gerer la collision entre enemies et missile*/
        handle_sprites_collision(&(world->missile), &world->enemies[i]);
    }
}


/**
*\brief fonction qui implémente les règles du jeu
*\param world les données du monde
*/

void compute_game(world_t* world) {
    if (world->etat_partie == 0) {  // If the game is ongoing
        for (int i = 0; i < NB_ENEMIES; i++) {
            if (world->vaisseau.is_visible == 0) {  // If the player has lost
                world->etat_partie = 1;
                printf("You lost\n");
                printf("Your current score was %d\n", compteur_score(world));
                printf("Your score was reset to 0\n");
                break;
            }

            if (compteur_score(world) == NB_ENEMIES && world->vaisseau.is_visible == 1) {  // If the player has won
                world->etat_partie = 1;
                printf("You Won\n");
                printf("Your Final score has been doubled to %d\n", compteur_score(world) * 2);
                break;
            }
        }

        // Check if the player didn't lose but failed to kill all enemies
        if (world->etat_partie == 0 && world->vaisseau.is_visible == 1 && cpt_enemies_dans_ecran(world) == 0 && cpt_depassement_bas(world) > 0) {
            world->etat_partie = 1;
            printf("You didn't die but you failed to kill all enemies\n");
            printf("Your current score is %d\n", compteur_score(world));
        }
    }

    // Additional check if the game is over and not all enemies were killed
    if (world->etat_partie == 1 && compteur_score(world) < NB_ENEMIES) {
        //printf("Game over and not all enemies were killed\n");
        //printf("Your final score is %d\n", compteur_score(world));
    }

    /*
    if (world->etat_partie == 1) {
        // Increment the counter for iterations after the game ends
        world->temps_dattend ++;

        // Display game over message only once
        if (world->temps_dattend == 1) {
            if (compteur_score(world) < NB_ENEMIES) {
                //printf("Game over and not all enemies were killed\n");
                //printf("Your final score is %d\n", compteur_score(world));
            }
        }

        // Check if the wait period is over
        if (world->temps_dattend >= WAIT_ITERATIONS) {
            world->gameover = 1;  
        }
    }
    */

    if (world->etat_partie == 1) {
        world->gameover = 1;
    }
}











/**
 * \brief La fonction met à jour les données en tenant compte de la physique du monde
 * \param les données du monde
 */

void update_data(world_t *world){
    /* Déplacement de l'ennemi */
    //world->ennemi.y = world->ennemi.y + world->ennemi.vitesse;
    //print_sprite(&(world->ennemi));

    /*Deplacement du missile*/
    world->missile.y = world->missile.y - world->missile.vitesse;
    //print_sprite(&(world->missile));

    /*blockage du dépassement à gauche*/
    depassement_gauche(&(world->vaisseau));

    /*blockage du dépassement à gauche pour enemies*/
    depassement_gauche_enemies(world);

     /*blockage du dépassement à droite*/
    depassement_droite(&(world->vaisseau));

    /*blockage du dépassement à droite pour enemies*/
    depassement_droite_enemies(world);

     /*blockage du dépassement d'ennemi en bas */
    //depassement_bas_ennemi(&(world->ennemi));

    /*collision de sprites entre ennemi et vaisseau*/
    //sprites_collide(&(world->vaisseau), &(world->ennemi));

    /*gerer la collision entre ennemi et vaisseau*/
    //handle_sprites_collision(&(world->vaisseau), &(world->ennemi));

     /*collision de sprites entre ennemi et missile*/
    //prites_collide(&(world->missile), &(world->ennemi));

    /*gerer la collision entre ennemi et missile*/
    //handle_sprites_collision(&(world->missile), &(world->ennemi));

    //deplacement enemies
    update_enemies(world);

    //compteur de depassement d'enemies
    //depassement_bas_enemies(world);
    //printf("le nombre d'enemies sortir de l'écran est %i\n",depassement_bas_enemies(world));

    //collisions
    collision(world);

    //Implementation de regles de jeu
    compute_game(world);
    
   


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
        if(event->key.keysym.sym == SDLK_LEFT ){
            //printf("Déplacement vers la gauche\n");
            world->vaisseau.x = world->vaisseau.x - VITESSE;
            //print_sprite(&(world->vaisseau));
            }
        if(event->key.keysym.sym == SDLK_RIGHT){
            //printf("Déplacement vers le droite\n");
            world->vaisseau.x = world->vaisseau.x  + VITESSE;
            //print_sprite(&(world->vaisseau));
        }
        if(event->key.keysym.sym == SDLK_SPACE){
            //printf("Affichage du missile\n");
            world->missile.x =  world->vaisseau.x + SHIP_SIZE/2 - MISSILE_SIZE/2 ;
            world->missile.y = world->vaisseau.y - SHIP_SIZE/2 ;
            world->missile.is_visible = 1;
            if(world->vaisseau.is_visible == 0){
                world->missile.is_visible = 0;
            }
            //print_sprite(&(world->missile));
        }
        if(event->key.keysym.sym == SDLK_ESCAPE){
            printf("Esc appuyé, FIN DU JEU\n");
            //printf("le nombre d'enemies sortir de l'écran est %i\n",depassement_bas_enemies(world));
            world->gameover = 1;
        }


    }
}

