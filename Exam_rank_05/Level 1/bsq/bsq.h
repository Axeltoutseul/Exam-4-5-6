#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

typedef struct s_game
{
    int nb_lines;
    char empty;
    char full;
    char obstacle;
    char **map;
}   t_game;
