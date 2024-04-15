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
*\brief fonction test qui teste  un depassement à gauche
*/
void test_depassement_gauche_param(sprite_t* sprite ,int x,int y,int h,int w,int v){
     init_sprite(sprite,x,y,h,w,v);   
      depassement_gauche(sprite);
      print_sprite(sprite);
}  

/**
*\brief fonction qui test la fonction depassement gauche sur plusieurs sprite
*/
void test_depassement_gauche(){
  sprite_t tom ;
  sprite_t pom ;
  sprite_t mom ;
  sprite_t yom ;
  sprite_t som ;
  test_depassement_gauche_param(&(tom),-100,50,32,32,2);
  test_depassement_gauche_param(&(pom),-400,75,32,32,2);
  test_depassement_gauche_param(&(mom),40,15,32,32,2);
  test_depassement_gauche_param(&(yom),200,12,32,32,2);
  test_depassement_gauche_param(&(som),10,25,32,32,2);
   
}
/**
*\brief fonction test qui teste  un depassement à droite
*/
void test_depassement_droite_param(sprite_t* sprite ,int x,int y,int h,int w,int v){
     init_sprite(sprite,x,y,h,w,v);   
      depassement_droite(sprite);
      print_sprite(sprite);
}

/***
/**
*\brief fonction qui test la fonction depassement droite sur plusieurs sprites
*/
void test_depassement_droite(){
  sprite_t tom ;
  sprite_t pom ;
  sprite_t mom ;
  sprite_t yom ;
  sprite_t som ;
  test_depassement_droite_param(&(tom),400,500,32,32,2);
  test_depassement_droite_param(&(pom),4000,75,32,32,2);
  test_depassement_droite_param(&(mom),300,15,32,32,2);
  test_depassement_droite_param(&(yom),200,12,32,32,2);
  test_depassement_droite_param(&(som),10,25,32,32,2);
}
/**
*\brief fonction test qui teste  un depassement en bas
*/
void test_depassement_bas_param(sprite_t* sprite ,int x,int y,int h,int w,int v){
     init_sprite(sprite,x,y,h,w,v);   
      depassement_bas_ennemi(sprite);
      print_sprite(sprite);
}

/**
*\brief fonction qui test la fonction depassement d'ennemi en bas sur plusieurs sprites
*/
void test_depassement_ennemi_bas(){
  sprite_t tom ;
  sprite_t pom ;
  sprite_t mom ;
  sprite_t yom ;
  sprite_t som ;
  test_depassement_bas_param(&(tom),0,500,32,32,2);
  test_depassement_bas_param(&(pom),18,750,32,32,2);
  test_depassement_bas_param(&(mom),50,150,32,32,2);
  test_depassement_bas_param(&(yom),20,800,32,32,2);
  test_depassement_bas_param(&(som),15,2500,32,32,2);
}
   


/**
*\brief fonction qui test la collisions entre deux sprites
*\param sp1 le premier sprite
*\param sp2 le deuxieme sprite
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
 *\@brief la fonction test la collision sentre sprite sur plusieurs cas spécifique
 */
void test_collide(){
  sprite_t tom ;
  sprite_t pom ;
  sprite_t mom ;
  sprite_t yom ;
  init_sprite(&(tom),200,400,30,5,4);
  init_sprite(&(pom),200,400,30,5,16);
  init_sprite(&(mom),250,415,30,5,16);
  init_sprite(&(yom),215,410,30,5,16);
  
  test_sprites_collide(&(tom),&(pom));
  test_sprites_collide(&(tom),&(yom));
  test_sprites_collide(&(tom),&(mom));
  test_sprites_collide(&(yom),&(pom));
  test_sprites_collide(&(yom),&(mom));

  handle_sprites_collision(&(tom),&(yom));
  handle_sprites_collision(&(tom),&(pom));
  handle_sprites_collision(&(pom),&(yom));
  handle_sprites_collision(&(mom),&(yom));  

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
    test_depassement_ennemi_bas();

    //test de collision entre deux sprites
    test_collide();

   

    
    
    return 0;
}
