/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast_utils_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sedemir <sedemir@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 14:06:35 by amsagman          #+#    #+#             */
/*   Updated: 2026/01/13 12:58:35 by sedemir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d_bonus.h"
#include <math.h>

float	calc_perp_dist(t_ray_cast *ray)
{
	if (ray->side == 0)
		return (ray->side_dist_x - ray->delta_dist_x);
	else
		return (ray->side_dist_y - ray->delta_dist_y);
}

void	calculate_texture_mapping(t_ray_cast *ray, t_player *player,
	float perp_wall_dist, t_game *game)
{
	double	wall_x;
	int		tex_x;

	if (ray->side == 0)
		wall_x = (player->y / BLOCK) + perp_wall_dist * ray->ray_dir_y;
	else
		wall_x = (player->x / BLOCK) + perp_wall_dist * ray->ray_dir_x;
	wall_x -= floor(wall_x);
	tex_x = (int)(wall_x * (double)64);
	if ((ray->side == 0 && ray->ray_dir_x > 0)
		|| (ray->side == 1 && ray->ray_dir_y < 0))
		tex_x = 64 - tex_x - 1;
	game->tex_x = tex_x;
}

float	distance(float x, float y)
{
	return (sqrt(x * x + y * y));
}

float	dist_fix(float dx, float dy, float player_angle)
{
	float	angle_diff;

	angle_diff = atan2(dy, dx) - player_angle;
	return (distance(dx, dy) * cos(angle_diff));
}
