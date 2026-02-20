/*
** EPITECH PROJECT, 2025
** cpooldayday
** File description:
** my_hunter
*/

#include "include/my.h"

void flag_h(void)
{
    write(1, "Clique sur Santa pour remettre sa position au début, attention vous n'avez que 3 vie\nLe programme utilise :\nsfRenderWindow pour la fenêtre\nsfSprite et sfTexture pour les images\nsfEvent pour gérer les clics et la fermeture de fenêtre\nsfClock pour gérer les animations du personnage et les sprites\nsfMusic pour la musique et les son\n", 336);
}

void fonction_princ(acceuil_t *acceuil)
{
    call_struct(acceuil);
    sfMusic_play(acceuil->music);
    sfSprite_setTexture(acceuil->my_sprite_home, acceuil->home, sfFalse);
    sfSprite_setTexture
    (acceuil->my_sprite_exit_button, acceuil->exit_button, sfTrue);
    sfSprite_setPosition(acceuil->my_sprite_button
        , acceuil->buton_position);
    sfSprite_setPosition(acceuil->my_sprite_exit_button
        , acceuil->exit_buton_position);
    acceuil->window = sfRenderWindow_create(acceuil->size
        , "Christmas Horror", sfClose | sfResize, NULL);
    while (sfRenderWindow_isOpen(acceuil->window)) {
        acceuil->time = sfClock_getElapsedTime(acceuil->clock).microseconds;
        sfRenderWindow_display(acceuil->window);
        my_display_window(acceuil->window, acceuil->event);
        clock_button(acceuil);
        sfRenderWindow_drawSprite(acceuil->window
            , acceuil->my_sprite_exit_button, NULL);
        sfRenderWindow_drawSprite(acceuil->window, acceuil->my_sprite_button, NULL);
    }
}
