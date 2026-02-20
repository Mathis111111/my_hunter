/*
** EPITECH PROJECT, 2025
** cpooldayday
** File description:
** my_hunter
*/

#include "include/my.h"

int main(int argc, char **argv)
{
    acceuil_t *acceuil = malloc(sizeof(acceuil_t));

    if (argc > 1) {
        if (argv[1][0] == '-' && argv[1][1] == 'h') {
            flag_h();
            return 0;
        }
    } else {
        fonction_princ(acceuil);
    }
    return 0;
}
