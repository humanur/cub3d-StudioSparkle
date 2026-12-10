/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sedemir <sedemir@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 21:36:58 by amsagman          #+#    #+#             */
/*   Updated: 2025/12/15 13:03:46 by sedemir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d_bonus.h"

void	put_pixel(int x, int y, int color, t_game *game)
{
	if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT)
		*(int *)(game->data + y * game->size_line + x * 4) = color;
}

static void	draw_textured_wall(t_game *game, t_wall_data *data)
{
	t_tex_data	tex;

	tex.tex_data = mlx_get_data_addr(game->textures[game->tex_id],
			&tex.bpp, &tex.size_line, &tex.endian);
	while (data->starty < data->end)
	{
		tex.tex_y = ((data->starty - (HEIGHT - data->height) / 2) * 64)
			/ data->height;
		if (tex.tex_y >= 0 && tex.tex_y < 64 && game->tex_x >= 0
			&& game->tex_x < 64)
		{
			tex.color = *(int *)(tex.tex_data + tex.tex_y * tex.size_line
					+ game->tex_x * (tex.bpp / 8));
			put_pixel(data->column, data->starty, tex.color, game);
		}
		data->starty++;
	}
}

static void	draw_wall_column(t_game *game, int column, float dist)
{
	t_wall_data	data;
	int			y;

	data.height = (BLOCK / dist) * (WIDTH / 2);
	data.starty = (HEIGHT - data.height) / 2;
	if (data.starty < 0)
		data.starty = 0;
	data.end = data.starty + data.height;
	if (data.end >= HEIGHT)
		data.end = HEIGHT - 1;
	data.column = column;
	y = 0;
	while (y < data.starty)
	{
		put_pixel(column, y, game->ceiling_color, game);
		y++;
	}
	draw_textured_wall(game, &data);
	while (data.starty < HEIGHT)
	{
		put_pixel(column, data.starty, game->floor_color, game);
		data.starty++;
	}
}

void	draw_line(t_player *player, t_game *game, float angle, int column)
{
	t_hit	hit;
	float	dist;
	float	dx;
	float	dy;

	hit = cast_ray_dda(player, game, angle);
	dx = hit.x - player->x;
	dy = hit.y - player->y;
	dist = dist_fix(dx, dy, player->angle);
	draw_wall_column(game, column, dist);
}

void	render_3d_view(t_game *game)
{
	float	fraction;
	float	ray_angle;
	int		column;

	fraction = PI / 3 / WIDTH;
	ray_angle = game->player.angle - PI / 6;
	column = 0;
	while (column < WIDTH)
	{
		draw_line(&game->player, game, ray_angle, column);
		ray_angle += fraction;
		column++;
	}
}
