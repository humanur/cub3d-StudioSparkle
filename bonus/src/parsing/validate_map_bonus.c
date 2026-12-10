/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_map_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sedemir <sedemir@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 00:00:00 by amsagman          #+#    #+#             */
/*   Updated: 2025/12/15 13:02:26 by sedemir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <../../includes/cub3d_bonus.h>

static int	validate_characters(t_game *game)
{
	int	y;
	int	x;

	y = 0;
	while (y < game->map_height / BLOCK)
	{
		x = 0;
		while (game->map[y][x])
		{
			if (!is_valid_char(game->map[y][x]))
				return (-1);
			x++;
		}
		y++;
	}
	return (0);
}

static void	set_player_direction(t_player *player, char direction)
{
	if (direction == 'N')
	{
		player->angle = 3 * PI / 2;
	}
	else if (direction == 'S')
	{
		player->angle = PI / 2;
	}
	else if (direction == 'E')
	{
		player->angle = 0;
	}
	else if (direction == 'W')
	{
		player->angle = PI;
	}
}

static void	setup_player_position(t_game *game, t_player *player, int x, int y)
{
	player->x = x * BLOCK + BLOCK / 2;
	player->y = y * BLOCK + BLOCK / 2;
	set_player_direction(player, game->map[y][x]);
	game->map[y][x] = '0';
}

static int	find_player(t_game *game, t_player *player)
{
	int	y;
	int	x;
	int	player_count;

	y = 0;
	player_count = 0;
	while (y < game->map_height / BLOCK)
	{
		x = 0;
		while (game->map[y][x])
		{
			if (game->map[y][x] == 'N' || game->map[y][x] == 'S' ||
				game->map[y][x] == 'E' || game->map[y][x] == 'W')
			{
				setup_player_position(game, player, x, y);
				player_count++;
			}
			x++;
		}
		y++;
	}
	if (player_count == 1)
		return (0);
	else
		return (-1);
}

int	validate_map(t_game *game, t_player *player)
{
	int	y;
	int	x;

	if (validate_characters(game) == -1)
		return (-1);
	if (find_player(game, player) == -1)
		return (-1);
	y = 0;
	while (y < game->map_height / BLOCK)
	{
		x = 0;
		while (game->map[y][x])
		{
			if (!check_walls(game, y, x))
				return (-1);
			if (!check_surrounding(game, y, x))
				return (-1);
			x++;
		}
		y++;
	}
	return (0);
}
