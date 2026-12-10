/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sedemir <sedemir@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 22:00:51 by amsagman          #+#    #+#             */
/*   Updated: 2026/01/13 12:57:58 by sedemir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d_bonus.h"
#include <math.h>

static void	init_ray(t_ray_cast *ray, t_player *player, float ray_angle)
{
	ray->ray_dir_x = cos(ray_angle);
	ray->ray_dir_y = sin(ray_angle);
	ray->map_x = (int)(player->x / BLOCK);
	ray->map_y = (int)(player->y / BLOCK);
	if (ray->ray_dir_x == 0)
		ray->delta_dist_x = VERY_LARGE_DIST;
	else
		ray->delta_dist_x = fabs(1 / ray->ray_dir_x);
	if (ray->ray_dir_y == 0)
		ray->delta_dist_y = VERY_LARGE_DIST;
	else
		ray->delta_dist_y = fabs(1 / ray->ray_dir_y);
}

static void	init_step_and_side(t_ray_cast *ray, t_player *player)
{
	if (ray->ray_dir_x < 0)
	{
		ray->step_x = -1;
		ray->side_dist_x = (player->x / BLOCK - ray->map_x) * ray->delta_dist_x;
	}
	else
	{
		ray->step_x = 1;
		ray->side_dist_x = (ray->map_x + 1.0 - player->x / BLOCK)
			* ray->delta_dist_x;
	}
	if (ray->ray_dir_y < 0)
	{
		ray->step_y = -1;
		ray->side_dist_y = (player->y / BLOCK - ray->map_y) * ray->delta_dist_y;
	}
	else
	{
		ray->step_y = 1;
		ray->side_dist_y = (ray->map_y + 1.0 - player->y / BLOCK)
			* ray->delta_dist_y;
	}
}

static void	perform_dda(t_ray_cast *ray, t_game *game)
{
	int	hit;

	hit = 0;
	while (hit == 0)
	{
		if (ray->side_dist_x < ray->side_dist_y)
		{
			ray->side_dist_x += ray->delta_dist_x;
			ray->map_x += ray->step_x;
			ray->side = 0;
		}
		else
		{
			ray->side_dist_y += ray->delta_dist_y;
			ray->map_y += ray->step_y;
			ray->side = 1;
		}
		if (ray->map_x < 0 || ray->map_y < 0 || !game->map[ray->map_y]
			|| !game->map[ray->map_y][ray->map_x])
			break ;
		if (game->map[ray->map_y][ray->map_x] == '1')
			hit = 1;
	}
}

static int	wall_direction(t_ray_cast *ray)
{
	if (ray->side == 0)
	{
		if (ray->ray_dir_x > 0)
			return (TEX_W);
		else
			return (TEX_E);
	}
	else
	{
		if (ray->ray_dir_y > 0)
			return (TEX_N);
		else
			return (TEX_S);
	}
}

t_hit	cast_ray_dda(t_player *player, t_game *game, float ray_angle)
{
	t_ray_cast	ray;
	float		perp_wall_dist;
	t_hit		hit;

	init_ray(&ray, player, ray_angle);
	init_step_and_side(&ray, player);
	perform_dda(&ray, game);
	game->tex_id = wall_direction(&ray);
	perp_wall_dist = calc_perp_dist(&ray);
	calculate_texture_mapping(&ray, player, perp_wall_dist, game);
	hit.x = player->x + perp_wall_dist * ray.ray_dir_x * BLOCK;
	hit.y = player->y + perp_wall_dist * ray.ray_dir_y * BLOCK;
	return (hit);
}
