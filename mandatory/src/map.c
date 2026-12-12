#include "../includes/cub3d.h"

bool	touch(float px, float py, t_game *game)
{
	int	x;
	int	y;

	if (px < 0 || px >= game->map_width || py < 0 || py >= game->map_height)
		return (true);
	x = px / BLOCK;
	y = py / BLOCK;
	if (!game->map[y] || !game->map[y][x])
		return (true);
	if (game->map[y][x] == '1')
		return (true);
	return (false);
}
