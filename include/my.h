/*
** EPITECH PROJECT, 2025
** my_printf
** File description:
** Header for setting_up
*/


#ifndef MY_H_
    #define MY_H_
    #include <SFML/Graphics.h>
    #include <SFML/Audio.h>
    #include <stdio.h>
    #include <stdlib.h>
    #include <stdarg.h>
    #include <unistd.h>

typedef struct acceuil_s {
    sfRenderWindow *window;
    sfVideoMode size;
    sfEvent event;
    sfTexture *home;
    sfSprite *my_sprite_home;
    sfTexture *button;
    sfTexture *button2;
    sfTexture *exit_button;
    sfSprite *my_sprite_exit_button;
    sfSprite *my_sprite_button;
    sfVector2f buton_position;
    sfVector2f exit_buton_position;
    sfClock *clock;
    sfMusic *music;
    float time;
    int i;
} acceuil_t;
typedef struct game_s {
    sfTexture *game_image;
    sfSprite *my_sprite_game_image;
    sfTexture *heart3;
    sfTexture *heart2;
    sfTexture *heart1;
    sfSprite *my_sprite_heart;
    sfSprite *my_sprite_perso;
    sfVector2f heart_position;
    sfVector2f perso_position;
    sfClock *clock;
    sfClock *clock_2;
    float time;
    float time_2;
    sfTexture *gameover;
    sfSprite *my_sprite_gameover;
} game_t;
typedef struct perso_s {
    sfVector2f perso_scales;
    sfTexture *perso;
    sfIntRect rect;
    int life;
} perso_t;
typedef struct screamer_s {
    sfTexture *image_screamer;
    sfSprite *my_sprite_image_screamer;
    sfClock *clock_screamer;
    float time_screamer;
    sfMusic *music_scream;
} screamer_t;
void flag_h(void);
void fonction_princ(acceuil_t *acceuil);
int main(int argc, char **argv);
void my_display_window(sfRenderWindow *window, sfEvent event);
void play_game(sfRenderWindow *window, sfEvent event);
void clock_button(acceuil_t *acceuil);
void call_struct(acceuil_t *acceuil);
#endif /* !MY_H_ */
