/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move_player_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sedemir <sedemir@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 23:17:49 by amsagman          #+#    #+#             */
/*   Updated: 2025/12/15 15:31:05 by sedemir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d_bonus.h"
#include <math.h>

static void	calculate_forward_movement(t_player *player, t_move_data *data)
{
	if (player->key_up)
	{
		*(data->new_x) += data->cos_a * data->speed;
		*(data->new_y) += data->sin_a * data->speed;
	}
	if (player->key_down)
	{
		*(data->new_x) -= data->cos_a * data->speed;
		*(data->new_y) -= data->sin_a * data->speed;
	}
}

static void	calculate_strafe_movement(t_player *player, t_move_data *data)
{
	if (player->key_left)
	{
		*(data->new_x) += data->sin_a * data->speed;
		*(data->new_y) -= data->cos_a * data->speed;
	}
	if (player->key_right)
	{
		*(data->new_x) -= data->sin_a * data->speed;
		*(data->new_y) += data->cos_a * data->speed;
	}
}

static void	calculate_new_position(t_player *player, t_game *game,
		float *nx, float *ny)
{
	t_move_data	data;

	*nx = player->x;
	*ny = player->y;
	data.new_x = nx;
	data.new_y = ny;
	data.cos_a = cos(player->angle);
	data.sin_a = sin(player->angle);
	data.speed = (game->map_width / 1024.0) * 2;
	calculate_forward_movement(player, &data);
	calculate_strafe_movement(player, &data);
}

static void	try_move(t_player *player, t_game *game, float dx, float dy)
{
	float	nx;
	float	ny;
	double	radius;

	nx = player->x + dx;
	ny = player->y + dy;
	radius = 12.0;
	if (!is_colliding(game, nx, player->y, radius))
		player->x = nx;
	if (!is_colliding(game, player->x, ny, radius))
		player->y = ny;
}

void	move_player(t_player *player, t_game *game)
{
	float	new_x;
	float	new_y;

	handle_rotation(player);
	calculate_new_position(player, game, &new_x, &new_y);
	try_move(player, game, new_x - player->x, new_y - player->y);
}
