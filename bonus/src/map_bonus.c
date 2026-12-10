/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_bonus.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amsagman <amsagman@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 22:06:35 by amsagman          #+#    #+#             */
/*   Updated: 2025/12/15 14:35:12 by amsagman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d_bonus.h"
#include <math.h>

bool	touch(float px, float py, t_game *game)
{
	int	x;
	int	y;

	if (px < 0 || px >= game->map_width || py < 0 || py >= game->map_height)
		return (true);
	x = (int)(px / BLOCK);
	y = (int)(py / BLOCK);
	if (!game->map[y])
		return (true);
	if (x < 0)
		return (true);
	if ((size_t)x >= ft_strlen(game->map[y]))
		return (true);
	if (game->map[y][x] == '1')
		return (true);
	return (false);
}

static bool	check_row_collision(t_game *g, int y, int min_x, int max_x)
{
	int		x;
	size_t	rowlen;

	if (y < 0 || !g->map[y])
		return (true);
	rowlen = ft_strlen(g->map[y]);
	x = min_x;
	while (x <= max_x)
	{
		if (x < 0)
			return (true);
		if ((size_t)x >= rowlen)
			return (true);
		if (g->map[y][x] == '1')
			return (true);
		x++;
	}
	return (false);
}

bool	is_colliding(t_game *g, double cx, double cy, double r)
{
	int	min_x;
	int	max_x;
	int	min_y;
	int	max_y;
	int	y;

	min_x = (int)floor((cx - r) / BLOCK);
	max_x = (int)floor((cx + r) / BLOCK);
	min_y = (int)floor((cy - r) / BLOCK);
	max_y = (int)floor((cy + r) / BLOCK);
	y = min_y;
	while (y <= max_y)
	{
		if (check_row_collision(g, y, min_x, max_x))
			return (true);
		y++;
	}
	return (false);
}
