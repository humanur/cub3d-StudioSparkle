/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move_player.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amsagman <amsagman@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 23:17:49 by amsagman          #+#    #+#             */
/*   Updated: 2025/12/15 13:16:16 by amsagman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"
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
	data.speed = (game->map_width / 1024.0) * 3;
	calculate_forward_movement(player, &data);
	calculate_strafe_movement(player, &data);
}

static void	apply_movement_if_safe(t_player *player, t_game *game,
		float nx, float ny)
{
	if (!touch(nx, ny, game))
	{
		player->x = nx;
		player->y = ny;
	}
}

void	move_player(t_player *player, t_game *game)
{
	float	new_x;
	float	new_y;

	handle_rotation(player);
	calculate_new_position(player, game, &new_x, &new_y);
	apply_movement_if_safe(player, game, new_x, new_y);
}
