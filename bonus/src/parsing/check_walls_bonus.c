/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_walls_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sedemir <sedemir@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/12 16:42:53 by sedemir           #+#    #+#             */
/*   Updated: 2025/12/15 17:50:08 by sedemir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <../../includes/cub3d_bonus.h>

int	check_walls(t_game *game, int y, int x)
{
	int	map_grid_height;

	map_grid_height = game->map_height / BLOCK;
	if (y == 0 || y == map_grid_height - 1)
		return (game->map[y][x] == '1' || game->map[y][x] == ' ');
	if (x == 0 || x == (int)ft_strlen(game->map[y]) - 1)
		return (game->map[y][x] == '1' || game->map[y][x] == ' ');
	return (1);
}

static int	check_vertical_neighbors(t_game *game, int y, int x)
{
	int	prev_len;
	int	next_len;

	if (y > 0)
	{
		prev_len = (int)ft_strlen(game->map[y - 1]);
		if (x >= prev_len || game->map[y - 1][x] == ' ')
			return (0);
	}
	if (y < (game->map_height / BLOCK) - 1)
	{
		next_len = (int)ft_strlen(game->map[y + 1]);
		if (x >= next_len || game->map[y + 1][x] == ' ')
			return (0);
	}
	return (1);
}

int	check_surrounding(t_game *game, int y, int x)
{
	int	line_len;

	if (game->map[y][x] != '0')
		return (1);
	if (!check_vertical_neighbors(game, y, x))
		return (0);
	line_len = (int)ft_strlen(game->map[y]);
	if (x > 0 && game->map[y][x - 1] == ' ')
		return (0);
	if (x + 1 < line_len && game->map[y][x + 1] == ' ')
		return (0);
	return (1);
}

static int	p_line(t_game *game, char *line, t_map_data *data)
{
	if (!line)
		return (1);
	if (!data->map_started && !is_map_line(line))
		return (0);
	data->map_started = 1;
	if (process_map_line(line, game, data->vars, &data->max_width) == -1)
		return (-1);
	return (0);
}

int	read_map_grid(t_game *game, int fd)
{
	char		*line;
	t_map_data	data;
	int			result;

	game->map = galloc(sizeof(char *) * 1000);
	if (!game->map)
		return (-1);
	ft_bzero(data.vars, sizeof(int) * 2);
	data.max_width = 0;
	data.map_started = 0;
	while (1)
	{
		line = read_line(fd);
		result = p_line(game, line, &data);
		if (result == 1)
			break ;
		if (result == -1)
			return (-1);
	}
	game->map[data.vars[0]] = NULL;
	game->map_height = data.vars[0] * BLOCK;
	game->map_width = data.max_width * BLOCK;
	return (0);
}
