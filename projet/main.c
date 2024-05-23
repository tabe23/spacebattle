/**
 * \file main.c
 * \brief Programme principal initial du jeu
 * \author TABE Manuel
 * \version 1.0
 * \date 09 avril 2024
 */

#include "sdl2-light.h"
 #include "sdl2-ttf-light.h"
#include "data.h"
#include "graphique.h"
#include "logique.h"


/**
 *  \brief programme principal qui implémente la boucle du jeu
 */
int main(int argc, char* args[]) {
    SDL_Event event;
    world_t world;
    textures_t textures;
    SDL_Renderer *renderer;
    SDL_Window *window;

    // Initialisation du jeu
    init(&window, &renderer, &textures, &world);
    
    // Animer la page de bienvenue
    animate_welcome(renderer, &textures);

    while (!is_game_over(&world)) { // Tant que le jeu n'est pas fini
        
        // Gestion des évènements
        handle_events(&event, &world);
        
        // Mise à jour des données liées à la physique du monde
        update_data(&world, &textures, renderer); // Passe les textures et le renderer pour les effets de collision
        
        // Rafraîchissement de l'écran
        refresh_graphics(renderer, &world, &textures, 0, 0); // Passe 0 pour indiquer que ce n'est pas la page de bienvenue
        
        // Pause de 10 ms pour contrôler la vitesse de rafraîchissement
        SDL_Delay(10);
    }
    
    // Nettoyage final
    clean(window, renderer, &textures, &world);

    return 0;
}
