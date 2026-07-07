#include "life.h"

char **set_map(int width, int height)
{
    int i = 0;
    int j;
    char **map = (char **)malloc(sizeof(char *) * (height + 1));
    if (!map)
        return NULL;
    while (i < height)
    {
        j = 0;
        map[i] = (char *)malloc(sizeof(char) * (width + 1));
        if (!map[i])
            return NULL;
        while (j < width)
            map[i][j++] = ' ';
        map[i][j] = 0;
        i++;
    }
    map[i] = 0;
    return map;
}

t_game *init_game(char **argv)
{
    t_game *game = (t_game *)malloc(sizeof(t_game));
    if (!game)
        return NULL;
    game->width = atoi(argv[1]);
    game->height = atoi(argv[2]);
    game->iter = atoi(argv[3]);
    game->map = set_map(game->width, game->height);
    game->new_map = set_map(game->width, game->height);
    return game;
}

void copy_map(t_game *game)
{
    int i = 0;
    int j;

    while (i < game->height)
    {
        j = 0;
        while (j < game->width)
        {
            game->map[i][j] = game->new_map[i][j];
            j++;
        }
        i++;
    }
}

void draw_map(t_game *game)
{
    int i = 0;
    int j = 0;
    int x = 0;
    char c;

    while (read(0, &c, 1) == 1)
    {
        if (c == 'x')
        {
            x++;
            if (x % 2 == 1)
                game->map[i][j] = '0';
        }
        if (c == 'w')
        {
            i--;
            if (x % 2 == 1)
                game->map[i][j] = '0';
        }
        if (c == 'a')
        {
            j--;
            if (x % 2 == 1)
                game->map[i][j] = '0';
        }
        if (c == 's')
        {
            i++;
            if (x % 2 == 1)
                game->map[i][j] = '0';
        }
        if (c == 'd')
        {
            j++;
            if (x % 2 == 1)
                game->map[i][j] = '0';
        }
    }
}

void display_map(t_game *game)
{
    int i = 0;
    int j;

    while (i < game->height)
    {
        j = 0;
        while (j < game->width)
        {
            if (game->map[i][j] == '0')
                putchar('0');
            if (game->map[i][j] == ' ' && j > 0 && game->map[i][j - 1] == '0')
                putchar(' ');
            j++;
        }
        putchar('\n');
        i++;
    }
}

int count_neighbors(t_game *game, int i, int j)
{
    int count = 0;
    if (i > 0 && j > 0 && game->map[i - 1][j - 1] == '0')
        count++;
    if (i > 0 && game->map[i - 1][j] == '0')
        count++;
    if (i > 0 && j < game->width - 1 && game->map[i - 1][j + 1] == '0')
        count++;
    if (j > 0 && game->map[i][j - 1] == '0')
        count++;
    if (j < game->width - 1 && game->map[i][j + 1] == '0')
        count++;
    if (i < game->height - 1 && j > 0 && game->map[i + 1][j - 1] == '0')
        count++;
    if (i < game->height - 1 && game->map[i + 1][j] == '0')
        count++;
    if (i < game->height - 1 && j < game->width - 1 && game->map[i + 1][j + 1] == '0')
        count++;
    return count;
}

void change_map(t_game *game)
{
    int i = 0;
    int j;

    while (i < game->height)
    {
        j = 0;
        while (j < game->width)
        {
            if (game->map[i][j] == ' ')
            {
                if (count_neighbors(game, i, j) >= 3)
                    game->new_map[i][j] = '0';
                else
                    game->new_map[i][j] = ' ';
            }
            else
            {
                if (count_neighbors(game, i, j) < 2)
                    game->new_map[i][j] = ' ';
                else
                    game->new_map[i][j] = '0';
            }
            j++;
        }
        i++;
    }
    copy_map(game);
}

void free_2d_array(char **map, int size)
{
    int i = 0;
    while (i < size)
        free(map[i++]);
    free(map);
}

int main(int argc, char **argv)
{
    if (argc != 4)
        return -1;
    t_game *game = init_game(argv);
    draw_map(game);
    int i = 0;
    while (i < game->iter)
    {
        change_map(game);
        i++;
    }
    display_map(game);
    free_2d_array(game->map, game->height);
    free_2d_array(game->new_map, game->height);
    free(game);
    return 0;
}
