/**
 * \file graphique.c
 * \brief Programme contenant la partie graphique du jeu
 * \author TABE Manuel
 * \version 1.0
 * \date 09 avril 2024
 */

 #include "graphique.h"
 #include "sdl2-ttf-light.h"


/**
 * \brief La fonction nettoie les textures
 * \param textures les textures
*/

void clean_textures(textures_t *textures){
    clean_texture(textures->background);
    clean_texture(textures->vaisseau);
    clean_texture(textures->ennemi);
    clean_texture(textures->missile);
    clean_font(textures->font);
}

/**
 * \brief La fonction initialise les texures
 * \param screen la surface correspondant à l'écran de jeu
 * \param textures les textures du jeu
*/

void  init_textures(SDL_Renderer *renderer, textures_t *textures){
    textures->background = load_image("ressources/background-two.bmp",renderer);
    textures->vaisseau = load_image( "ressources/spaceship.bmp",renderer);
    textures->ennemi = load_image( "ressources/enemy.bmp",renderer);
    textures->missile = load_image( "ressources/missile.bmp",renderer);
    textures->font = load_font("Times_New_Roman.ttf",14);
    textures->explosion = load_image("/home/profil/tabeojon1u/Bureau/git/methodo2024-ispi-tp-ei3-tabe-tchente/projet/ressources/explosion.bmp",renderer);
    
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
*\brief fonction qui applique la texture texture associée au sprite sur le renderer renderer à la position indiquée dans le sprite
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
*\brief fonction qui applique, pour chaque ennemi, la texture d’un ennemi à sa position dans le renderer
*\param renderer 
*\param texture
*\param world les données du monde
*/
void apply_enemies(SDL_Renderer *renderer, SDL_Texture *texture, world_t * world){
    for(int i=0; i < NB_ENEMIES; i++){
        if(world->enemies[i].is_visible){
            apply_texture(texture,renderer,world->enemies[i].x,world->enemies[i].y);
        }
    }
}

/**
*\brief fonction qui affiche les texts sur l'ecran du jeu
*\param renderer 
*\param font
*\param world les données du monde
*/
void apply_message(SDL_Renderer *renderer, TTF_Font *font, world_t * world){
    if (world->etat_partie == 0){
        char message_score[1000];
        int sc = compteur_score(world);
        sprintf(message_score,"SCORE: %d",sc);
        apply_text(renderer,10,10,100,50,message_score,font);
    }

    if (world->etat_partie == 1){
        char lost[] = "YOU LOST";
        char tom[] = "SCORE : 0";
        apply_text(renderer,SCREEN_WIDTH/2 -50 ,SCREEN_HEIGHT/2- 50,100,50,lost,font);
        apply_text(renderer,SCREEN_WIDTH/2 -50 ,SCREEN_HEIGHT/2,100,50,tom,font);
        
    }

    if (world->etat_partie == 2){
        char end[] = "YOU WON";
        char yom[1000];
        int sc = compteur_score(world) * 2;
        sprintf(yom,"SCORE: %d",sc);
        apply_text(renderer,SCREEN_WIDTH/2 -50 ,SCREEN_HEIGHT/2- 50,100,50,end,font);
        apply_text(renderer,SCREEN_WIDTH/2 -50 ,SCREEN_HEIGHT/2,100,50,yom,font);
    }

    if (world->etat_partie == 3){
        char pom[1000];
        int nr = world->cpt_outgone;
        sprintf(pom,"%d ESCAPED",nr);
        char yom[1000];
        int sc = compteur_score(world);
        sprintf(yom,"SCORE: %d",sc);
        apply_text(renderer,SCREEN_WIDTH/2 -50 ,SCREEN_HEIGHT/2- 50,100,50,pom,font);
        apply_text(renderer,SCREEN_WIDTH/2 -50 ,SCREEN_HEIGHT/2,100,50,yom,font);
    }
    
}

/**
 * \brief Fonction qui affiche la page de bienvenue avant le début du jeu
 * \param renderer le renderer
 * \param textures les textures
 * \param y_position la position verticale de la texture
 */
void display_welcome(SDL_Renderer *renderer, textures_t *textures, int y_position) {
    // Effacer le rendu actuel
    clear_renderer(renderer);
    
    // Appliquer la texture du fond de la page de bienvenue
    apply_texture(textures->welcome_background, renderer, 0, y_position);
    
    // Afficher le texte "Welcome" au centre de l'écran
    apply_text(renderer, SCREEN_WIDTH / 2 - 50, y_position + SCREEN_HEIGHT / 2 - 25, 100, 50, "WELCOME", textures->font);
    
    // Mettre à jour l'écran
    update_screen(renderer);
}

/**
 * \brief Fonction qui anime la page de bienvenue en la faisant glisser vers le bas
 * \param renderer le renderer
 * \param textures les textures
 */
void animate_welcome(SDL_Renderer *renderer, textures_t *textures) {
    int y_position = -SCREEN_HEIGHT; // Commence au-dessus de l'écran

    while (y_position < 0) {
        refresh_graphics(renderer, NULL, textures, 1, y_position); // Passe 1 pour indiquer que c'est la page de bienvenue
        y_position += 5; // Déplacer vers le bas de 5 pixels à chaque itération
        SDL_Delay(10); // Pause pour contrôler la vitesse de l'animation
    }

    // Afficher la page de bienvenue en position finale pour un court moment
    refresh_graphics(renderer, NULL, textures, 1, 0); // Affiche la page de bienvenue en position finale
    SDL_Delay(1000);
}

/**
 * \brief Affiche une explosion à la position spécifiée
 * \param renderer le renderer
 * \param x la position x de l'explosion
 * \param y la position y de l'explosion
 * \param textures les textures du jeu
 */
void trigger_explosion(SDL_Renderer *renderer, int x, int y, textures_t *textures) {
    // Affiche l'explosion (supposons que vous avez une texture d'explosion)
    apply_texture(textures->explosion, renderer, x, y);
    update_screen(renderer);
    SDL_Delay(50); // Pause pour que l'explosion soit visible pendant un court moment
}





/**
 * \brief La fonction rafraîchit l'écran en fonction de l'état des données du monde
 * \param renderer le renderer
 * \param world les données du monde
 * \param textures les textures
 * \param is_welcome_page un indicateur pour déterminer si c'est la page de bienvenue
 * \param y_position la position verticale de la texture de bienvenue (utilisée seulement si is_welcome_page est vrai)
 */
void refresh_graphics(SDL_Renderer *renderer, world_t *world, textures_t *textures, int is_welcome_page, int y_position) {
    // Si c'est la page de bienvenue, afficher la page de bienvenue avec la position donnée
    if (is_welcome_page) {
        display_welcome(renderer, textures, y_position);
        return;
    }
    
    // Sinon, afficher le jeu normalement
    
    // Vider le renderer
    clear_renderer(renderer);
    
    // Appliquer les textures dans le renderer
    apply_background(renderer, textures);
    apply_sprite(renderer, textures->vaisseau, &(world->vaisseau));
    apply_sprite(renderer, textures->missile, &(world->missile));
    apply_enemies(renderer, textures->ennemi, world);
    apply_message(renderer, textures->font, world);
    
    // Mettre à jour l'écran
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
 * \brief Fonction qui initialise le jeu: initialisation de la partie graphique (SDL), chargement des textures, initialisation des données
 * \param window la fenêtre du jeu
 * \param renderer le renderer
 * \param textures les textures
 * \param wordl le monde
 */
void init(SDL_Window **window, SDL_Renderer **renderer, textures_t *textures, world_t *world) {
    init_ttf();
    init_sdl(window, renderer, SCREEN_WIDTH, SCREEN_HEIGHT);
    init_data(world);
    
    // Charger les textures
    init_textures(*renderer, textures);
    
    // Charger la texture du fond de la page de bienvenue
    textures->welcome_background = load_image("ressources/welcome_background.bmp", *renderer);
}