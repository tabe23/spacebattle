/**
*\file tests.c
*\brief Programme qui test toutes les fonctions logique
*\author TABE Manuel
*\date 10 avril 2024
*\version 1.0
*/

#include "logique.h"
#include "data.h"
#include <stdio.h>

/**
*\brief fonction qui initialise et affiche un sprite donné
*/
void test_init_sprite_param(sprite_t* sprite ,int x,int y,int h,int w,int v){
        init_sprite(sprite,x,y,h,w,v);
        print_sprite(sprite);
}


/**
*\brief fonction qui appel la fonction test_init_sprite_param plusieurs fois
*/
void test_init_sprite(){
    sprite_t tom ;
    sprite_t pom ;
    sprite_t mom ;
    sprite_t yom ;
    sprite_t som ;
    test_init_sprite_param(&(tom),10,25,32,32,2);
    test_init_sprite_param(&(pom),25,45,32,32,2);   
    test_init_sprite_param(&(mom),77,49,32,32,2);   
    test_init_sprite_param(&(yom),56,84,32,32,2);   
    test_init_sprite_param(&(som),65,21,32,32,2);          
}

/**
*\brief fonction qui test la fonction depassement gauche
*/
void test_depassement_gauche(){
    sprite_t sprite;
    depassement_gauche(&(sprite));
    if (sprite.x < 0){
        printf("le vaisseau dépasse a gauche\n");
    }
    else{
        printf("le vaisseau ne dépasse pas à gauche\n");
    }
}

/**
*\brief fonction qui test la fonction depassement droite
*/
void test_depassement_droite(){
    sprite_t sprite;
    depassement_droite(&(sprite));
    if (sprite.x > SCREEN_WIDTH - SHIP_SIZE){
        printf("le vaisseau dépasse a droite\n");
    }
    else{
        printf("le vaisseau ne dépasse pas à droite\n");
    }
}

/**
*\brief fonction qui test la fonction depassement d'ennemi en bas
*/
void test_depassement_ennemi_bas(sprite_t* sprite){
    depassement_bas_ennemi(sprite);
    if (sprite->y > SCREEN_WIDTH - SHIP_SIZE){
        printf("le vaisseau d'ennemi dépasse en bas\n");
    }
    else{
        printf("le vaisseau d'ennemi ne dépasse pas en bas\n");
    }
}

/**
*\brief fonction qui test la collisions entre deux sprites
*\param sp1 le premier sprite
*\param sp2 la deuxieme sprite
*/
void test_sprites_collide(sprite_t *sp2, sprite_t *sp1){
    if(sprites_collide(sp1,sp2)){
        printf("Les deux sprites sont en collision\n");
    }
    else{
        printf("Les deux sprites ne sont pas en collision\n");
    }
}

/**
*\brief fonction qui test la collisions entre deux sprites
*\param sp1 le premier sprite
*\param sp2 la deuxieme sprite
*/
void test_handle_sprites_collision(sprite_t *sp2, sprite_t *sp1){
    handle_sprites_collision(sp1,sp2);
}




/**
 *  \brief programme principal qui test les fonctions
 */

int main(int argc, char* args[]){
    sprite_t exemple;
    sprite_t exemple_2;

     //test pour initialiser les differents sprites
    test_init_sprite(&(exemple),25,45,32,32,2);

    //test depassement gauche
    test_depassement_gauche();

    //test depassement droite
    test_depassement_droite();

    //test de depassement vers le bas d'un ennemi
    test_depassement_ennemi_bas(&(exemple));

    //test de collision entre deux sprites
    test_sprites_collide(&(exemple), &(exemple_2));

    //test de handle collision
    test_handle_sprites_collision(&(exemple), &(exemple_2));
    
    return 0;
}