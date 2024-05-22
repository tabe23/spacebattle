/**
 * \file data.h
 * \brief Toutes les constantes pour le jeu
 * \author TABE Manuel
 * \version 1.0
 * \date 9 avril 2024
 */
 
 #ifndef DATA_H
#define DATA_H

/**
 * \brief Largeur de l'écran de jeu
 */
#define SCREEN_WIDTH 2450

/**
 * \brief Hauteur de l'écran de jeu
 */
#define SCREEN_HEIGHT 1350

/**
 * \brief Vitesse du missile
 */
#define MISSLE_SPEED 20

/**
 * \brief Vitesse de mouvement du sprite
 */
#define VITESSE 20

/**
 * \brief Vitesse de mouvement d'ennemi'
 */
#define ENEMY_SPEED 1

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
 * \brief Nombres d'ennemis
*/

#define NB_ENEMIES 20

/**
 * \brief la distance verticale entre deux ennemis
*/

#define VERTICAL_DIST 2 * SHIP_SIZE

/**
 * \brief la distance nombre d'iterations avant la fermeture du jeu
*/

#define WAIT_ITERATIONS 120  //2 seconds 60FPS 







#endif //DATA_H