/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sedemir <sedemir@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 00:00:00 by amsagman          #+#    #+#             */
/*   Updated: 2025/12/15 17:50:57 by sedemir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <../../includes/cub3d_bonus.h>
#include <fcntl.h>
#include <unistd.h>

int	process_map_line(char *line, t_game *game, int *vars, size_t *mw)
{
	size_t	len;

	len = ft_strlen(line);
	if (len > 0 && line[0] != '\n')
	{
		if (vars[1])
			return (-1);
		game->map[vars[0]] = line;
		if (len > *mw)
			*mw = len;
		vars[0]++;
	}
	else
	{
		if (vars[0] > 0)
			vars[1] = 1;
	}
	return (0);
}

int	is_map_line(char *line)
{
	int	i;

	i = 0;
	while (line[i] && ft_isspace(line[i]))
		i++;
	if (line[i] == '1' || line[i] == '0')
		return (1);
	return (0);
}

static int	parse_step(t_game *game, char *filename,
	int (*parser)(t_game *, int))
{
	int	fd;
	int	result;

	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (-1);
	result = parser(game, fd);
	close(fd);
	if (result == -1)
		return (-1);
	return (0);
}

int	parse_map_file(t_game *game, char *filename)
{
	if (parse_step(game, filename, parse_textures) == -1)
		return (-1);
	if (parse_step(game, filename, parse_floor_ceiling) == -1)
		return (-1);
	if (parse_step(game, filename, read_map_grid) == -1)
		return (-1);
	return (0);
}
