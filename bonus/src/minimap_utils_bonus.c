#include "../includes/cub3d_bonus.h"

void	get_map_dims(t_game *game, int *w, int *h)
{
	int	y;
	int	len;

	y = 0;
	*w = 0;
	while (game->map[y])
	{
		len = ft_strlen(game->map[y]);
		if (len > *w)
			*w = len;
		y++;
	}
	*h = y;
}
