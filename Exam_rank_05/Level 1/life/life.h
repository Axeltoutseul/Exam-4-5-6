#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

typedef struct s_game
{
    int width;
    int height;
    int iter;
    char **map;
    char **new_map;
}   t_game;