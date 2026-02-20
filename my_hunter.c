/*
** EPITECH PROJECT, 2025
** cpooldayday
** File description:
** my_hunter
*/

#include "include/my.h"

void call_struct(acceuil_t *acceuil)
{
    sfVideoMode temp = {1920, 1080, 64};
    sfVector2f temp2 = {520, 350};
    sfVector2f temp_exit = {750, 450};

    acceuil->size = temp;
    acceuil->home = sfTexture_createFromFile("image/acceuil.jpeg", NULL);
    acceuil->my_sprite_home = sfSprite_create();
    acceuil->button = sfTexture_createFromFile("image/start button.png", NULL);
    acceuil->button2 = sfTexture_createFromFile
        ("image/start button_blanc.png", NULL);
    acceuil->my_sprite_button = sfSprite_create();
    acceuil->exit_button = sfTexture_createFromFile
        ("image/exit_button.png", NULL);
    acceuil->my_sprite_exit_button = sfSprite_create();
    acceuil->buton_position = temp2;
    acceuil->exit_buton_position = temp_exit;
    acceuil->clock = sfClock_create();
    acceuil->i = 0;
    acceuil->music = sfMusic_createFromFile("song/home_song.mp3");
}

void click_button(sfRenderWindow *window, sfEvent event)
{
    sfVector2i mouse;

    if (event.type == sfEvtMouseButtonPressed) {
        mouse = sfMouse_getPositionRenderWindow(window);
        if (mouse.x >= 520 && mouse.x <= 1400 &&
            mouse.y >= 400 && mouse.y <= 550)
            play_game(window, event);
        if (mouse.x >= 800 && mouse.x <= 1070 &&
            mouse.y >= 600 && mouse.y <= 680)
            sfRenderWindow_close(window);
    }
}

void my_display_window(sfRenderWindow *window, sfEvent event)
{
    while (sfRenderWindow_pollEvent(window, &event)) {
        if (event.type == sfEvtClosed)
            sfRenderWindow_close(window);
        click_button(window, event);
    }
}

void clock_button(acceuil_t *acceuil)
{
    if (acceuil->time >= 500000) {
        sfClock_restart(acceuil->clock);
        if (acceuil->i == 0) {
            acceuil->i = 1;
            sfSprite_setTexture(acceuil->
                my_sprite_button, acceuil->button, sfFalse);
        } else {
            acceuil->i = 0;
            sfSprite_setTexture(acceuil->
                my_sprite_button, acceuil->button2, sfFalse);
        }
    }
    sfRenderWindow_drawSprite(acceuil->window, acceuil->my_sprite_home, NULL);
}
