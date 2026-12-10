/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amsagman <amsagman@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 00:00:00 by amsagman          #+#    #+#             */
/*   Updated: 2025/12/15 14:35:28 by amsagman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d_bonus.h"
#include <math.h>

void	fill_square(t_game *game, t_rect rect)
{
	int	i;
	int	j;

	i = 0;
	while (i < rect.size)
	{
		j = 0;
		while (j < rect.size)
		{
			put_pixel(rect.x + j, rect.y + i, rect.color, game);
			j++;
		}
		i++;
	}
}

void	draw_minimap_background(t_game *game, int width, int height)
{
	int	x;
	int	y;

	y = 0;
	while (y < height)
	{
		x = 0;
		while (x < width)
		{
			put_pixel(MINIMAP_OFFSET_X + x, MINIMAP_OFFSET_Y + y,
				0xD3D3D3, game);
			x++;
		}
		y++;
	}
}

void	draw_minimap_grid(t_game *game, int off_x, int off_y)
{
	t_rect	rect;
	int		y;
	int		x;

	y = -1;
	rect.size = MINIMAP_SCALE;
	while (game->map[++y])
	{
		x = -1;
		while (game->map[y][++x])
		{
			rect.x = off_x + x * rect.size;
			rect.y = off_y + y * rect.size;
			if (game->map[y][x] == '1')
				rect.color = 0x696969;
			else if (ft_strchr("0NSEW", game->map[y][x]))
			{
				rect.color = 0xA9A9A9;
				fill_square(game, rect);
			}
			if (game->map[y][x] == '1')
				fill_square(game, rect);
		}
	}
}

void	draw_minimap_ray(t_game *game, float angle)
{
	float	r_x;
	float	r_y;
	float	cos_a;
	float	sin_a;

	r_x = game->player.x;
	r_y = game->player.y;
	cos_a = cos(angle);
	sin_a = sin(angle);
	while (!touch(r_x, r_y, game))
	{
		put_pixel(MINIMAP_OFFSET_X + (int)(r_x * MINIMAP_SCALE / BLOCK),
			MINIMAP_OFFSET_Y + (int)(r_y * MINIMAP_SCALE / BLOCK),
			0xC0C0C0, game);
		r_x += cos_a * 2;
		r_y += sin_a * 2;
	}
}

void	render_minimap(t_game *game)
{
	int		w;
	int		h;
	int		i;
	float	angle;
	t_rect	plr;

	get_map_dims(game, &w, &h);
	draw_minimap_background(game, w * MINIMAP_SCALE, h * MINIMAP_SCALE);
	draw_minimap_grid(game, MINIMAP_OFFSET_X, MINIMAP_OFFSET_Y);
	i = 0;
	while (i < WIDTH)
	{
		angle = (game->player.angle - PI / 6) + (i * (PI / 3)) / WIDTH;
		draw_minimap_ray(game, angle);
		i += 30;
	}
	plr.x = MINIMAP_OFFSET_X + (int)((game->player.x / BLOCK) * MINIMAP_SCALE);
	plr.y = MINIMAP_OFFSET_Y + (int)((game->player.y / BLOCK) * MINIMAP_SCALE);
	plr.size = 3;
	plr.color = 0x000000;
	fill_square(game, plr);
}
