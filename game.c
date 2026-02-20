/*
** EPITECH PROJECT, 2025
** cpooldayday
** File description:
** my_hunter
*/

#include "include/my.h"

static void call_struct_game(game_t *game)
{
    sfVector2f temp2 = {0, 0};
    sfVector2f heart_pos = {1300, 750};

    game->game_image = sfTexture_createFromFile("image/noel_decord.jpeg", NULL);
    game->my_sprite_game_image = sfSprite_create();
    game->heart3 = sfTexture_createFromFile("image/3_heart.png", NULL);
    game->heart2 = sfTexture_createFromFile("image/2_heart.png", NULL);
    game->heart1 = sfTexture_createFromFile("image/1_heart.png", NULL);
    game->my_sprite_heart = sfSprite_create();
    game->my_sprite_perso = sfSprite_create();
    game->heart_position = heart_pos;
    game->perso_position = temp2;
    game->clock = sfClock_create();
    game->clock_2 = sfClock_create();
    game->time = 0;
    game->time_2 = 0;
    game->gameover = sfTexture_createFromFile("image/game_over.jpg", NULL);
    game->my_sprite_gameover = sfSprite_create();
}

static void call_struct_perso(perso_t *perso)
{
    perso->perso = sfTexture_createFromFile("image/santa_clause.png", NULL);
    perso->perso_scales.x = 3;
    perso->perso_scales.y = 3;
    perso->rect.top = 0;
    perso->rect.left = 0;
    perso->rect.width = 110;
    perso->rect.height = 50;
    perso->life = 3;
}

static void call_struct_screamer(screamer_t *screamer)
{
    screamer->image_screamer =
        sfTexture_createFromFile("image/horror1.jpeg", NULL);
    screamer->my_sprite_image_screamer = sfSprite_create();
    screamer->clock_screamer = sfClock_create();
    screamer->time_screamer = 0;
    screamer->music_scream = sfMusic_createFromFile("song/scream_song.mp3");
}

static void my_display_window_forgame
(sfRenderWindow *window, sfEvent event, game_t *game)
{
    while (sfRenderWindow_pollEvent(window, &event)) {
        if (event.type == sfEvtClosed)
            sfRenderWindow_close(window);
    }
    sfRenderWindow_drawSprite(window, game->my_sprite_game_image, NULL);
    sfRenderWindow_drawSprite(window, game->my_sprite_heart, NULL);
}

void game_over(game_t *game, perso_t *perso, sfRenderWindow *window)
{
    if (perso->life == 2) {
        sfSprite_setTexture(game->my_sprite_heart, game->heart2, sfTrue);
        sfRenderWindow_drawSprite(window, game->my_sprite_heart, NULL);
    }
    if (perso->life == 1) {
        sfSprite_setTexture(game->my_sprite_heart, game->heart1, sfTrue);
        sfRenderWindow_drawSprite(window, game->my_sprite_heart, NULL);
    }
    if (perso->life == 0) {
        sfSprite_setTexture(game->my_sprite_gameover, game->gameover, sfTrue);
    }
}

static void display_santa_clause(game_t *game, perso_t *perso
    , sfRenderWindow *window)
{
    game->time = sfClock_getElapsedTime(game->clock).microseconds;
    game->time_2 = sfClock_getElapsedTime(game->clock_2).microseconds;
    sfSprite_setTexture(game->my_sprite_perso, perso->perso, sfTrue);
    sfSprite_setTextureRect(game->my_sprite_perso, perso->rect);
    if (game->time > 125000) {
        sfClock_restart(game->clock);
        game->perso_position.x += 100;
    }
    if (game->time_2 > 125000) {
        sfClock_restart(game->clock_2);
        perso->rect.left += 135;
        sfSprite_setTextureRect(game->my_sprite_perso, perso->rect);
    }
    if (perso->rect.left > 660)
        perso->rect.left = 0;
    if (game->perso_position.x <= 1850) {
        sfSprite_setPosition(game->my_sprite_perso, game->perso_position);
    } else {
        game->perso_position.y = rand() % 1000;
        game->perso_position.x = -200;
        perso->life--;
        game_over(game, perso, window);
    }
}

void display_screamer(screamer_t *screamer)
{
    screamer->time_screamer = sfClock_getElapsedTime
        (screamer->clock_screamer).microseconds;
    if (screamer->time_screamer > 9000000)
        sfMusic_play(screamer->music_scream);
    if (screamer->time_screamer > 10000000)
        sfSprite_setTexture(screamer->
            my_sprite_image_screamer, screamer->image_screamer, sfTrue);
    if (screamer->time_screamer > 10300000) {
        sfClock_restart(screamer->clock_screamer);
        sfSprite_setColor(screamer->
            my_sprite_image_screamer, sfColor_fromRGBA(0, 0, 0, 0));
    }
}

void mouse_sprite(sfRenderWindow *window, game_t *game, perso_t *perso)
{
    sfVector2i mouse = sfMouse_getPositionRenderWindow(window);
    sfFloatRect collision = sfSprite_getGlobalBounds(game->my_sprite_perso);

    if (sfMouse_isButtonPressed(sfMouseLeft)) {
        if (sfFloatRect_contains(&collision, mouse.x, mouse.y)) {
            game->perso_position.x = rand() % 800;
            game->perso_position.y = rand() % 500;
            perso->rect.left = 0;
            sfSprite_setPosition(game->my_sprite_perso, game->perso_position);
            sfSprite_setTextureRect(game->my_sprite_perso, perso->rect);
        }
    }
}

void play_game(sfRenderWindow *window, sfEvent event)
{
    game_t *game = malloc(sizeof(game_t));
    perso_t *perso = malloc(sizeof(perso_t));
    screamer_t *screamer = malloc(sizeof(screamer_t));

    call_struct_game(game);
    call_struct_perso(perso);
    call_struct_screamer(screamer);
    sfSprite_setTexture(game->my_sprite_game_image, game->game_image, sfTrue);
    sfSprite_setTexture(game->my_sprite_heart, game->heart3, sfTrue);
    sfSprite_setPosition(game->my_sprite_heart, game->heart_position);
    sfSprite_setScale(game->my_sprite_perso, perso->perso_scales);
    while (sfRenderWindow_isOpen(window)) {
        my_display_window_forgame(window, event, game);
        display_santa_clause(game, perso, window);
        display_screamer(screamer);
        mouse_sprite(window, game, perso);
        sfRenderWindow_drawSprite(window, game->my_sprite_perso, NULL);
        sfRenderWindow_drawSprite(window, screamer->my_sprite_image_screamer, NULL);
        sfRenderWindow_drawSprite(window, game->my_sprite_gameover, NULL);
        sfRenderWindow_display(window);
    }
}
