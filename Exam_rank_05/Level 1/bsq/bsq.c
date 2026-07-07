#include "bsq.h"

int ft_strlen(const char *str)
{
    int i = 0;
    while (str[i])
        i++;
    return i;
}

char *ft_strdup(const char *src)
{
    int i = 0;
    char *dest = (char *)malloc(sizeof(char) * ft_strlen(src) + 1);
    if (!dest)
        return NULL;
    while (src[i])
    {
        dest[i] = src[i];
        i++;
    }
    dest[i] = 0;
    return dest;
}

t_game *init_game(FILE *file)
{
    t_game *game = (t_game *)malloc(sizeof(t_game));
    size_t size = 0;
    int i = 0;
    char *line = NULL;

    if (!game)
        return NULL;
    fscanf(file, "%d%c%c%c\n", &game->nb_lines, &game->empty, &game->full, &game->obstacle);
    game->map = (char **)malloc(sizeof(char *) * game->nb_lines + 1);
    if (!game->map)
        return NULL;
    while (getline(&line, &size, file) != -1)
        game->map[i++] = ft_strdup(line);
    free(line);
    return game;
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
    if (argc != 2)
        return -1;
    FILE *file = fopen(argv[1], "r");
    t_game *game = init_game(file);
    int i = 0;
    while (i < game->nb_lines)
        printf("%s", game->map[i++]);
    free_2d_array(game->map, game->nb_lines);
    free(game);
    fclose(file);
    return 0;
}
