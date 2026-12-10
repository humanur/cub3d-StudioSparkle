/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mouse_handler_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sedemir <sedemir@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/12 14:49:34 by amsagman          #+#    #+#             */
/*   Updated: 2025/12/15 13:03:23 by sedemir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d_bonus.h"

int	mouse_handler(int x, int y, t_game *game)
{
	int		delta_x;

	(void)y;
	if (!game->player.mouse_active)
		return (0);
	delta_x = x - (WIDTH / 2);
	game->player.angle += delta_x * MOUSE_SENSITIVITY;
	if (game->player.angle > 2 * PI)
		game->player.angle -= 2 * PI;
	else if (game->player.angle < 0)
		game->player.angle += 2 * PI;
	mlx_mouse_move(game->mlx, game->win, WIDTH / 2, HEIGHT / 2);
	return (0);
}

void	mouse_toggle_handler(t_player *player)
{
	t_game	*game;

	game = player->game;
	if (player->mouse_active)
		player->mouse_active = 0;
	else
	{
		player->mouse_active = 1;
		mlx_mouse_move(game->mlx, game->win, WIDTH / 2, HEIGHT / 2);
	}
}
