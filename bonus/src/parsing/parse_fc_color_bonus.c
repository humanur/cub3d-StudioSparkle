/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_fc_color_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sedemir <sedemir@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/11 18:28:43 by sedemir           #+#    #+#             */
/*   Updated: 2026/01/08 12:58:56 by sedemir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <../../includes/cub3d_bonus.h>

static int	parse_floor_color(t_game *game, char *line, int i, int *found_f)
{
	if (line[i] == 'F' && line[i + 1] == ' ' && line[i + 2] != ' ')
	{
		if (*found_f > 0)
			return (-1);
		if (parse_color_line(&line[i], &game->floor_color) == -1)
			return (-1);
		(*found_f)++;
		return (1);
	}
	return (0);
}

static int	parse_ceiling_color(t_game *game, char *line, int i, int *found_c)
{
	if (line[i] == 'C' && line[i + 1] == ' ' && line[i + 2] != ' ')
	{
		if (*found_c > 0)
			return (-1);
		if (parse_color_line(&line[i], &game->ceiling_color) == -1)
			return (-1);
		(*found_c)++;
		return (1);
	}
	return (0);
}

static int	process_line(t_game *game, char *line, int *counts)
{
	int	result;

	if (line[0] == '\n' || line[0] == '\0')
		return (0);
	counts[2] = 0;
	while (line[counts[2]] && ft_isspace(line[counts[2]]))
		counts[2]++;
	if (line[counts[2]] == '1' || line[counts[2]] == '0')
		return (2);
	result = parse_floor_color(game, line, counts[2], &counts[0]);
	if (result == -1)
		return (-1);
	if (result == 0)
		result = parse_ceiling_color(game, line, counts[2], &counts[1]);
	if (result == -1)
		return (-1);
	return (0);
}

int	parse_floor_ceiling(t_game *game, int fd)
{
	char	*line;
	int		counts[3];
	int		result;

	ft_bzero(counts, sizeof(int) * 3);
	line = read_line(fd);
	while (line)
	{
		result = process_line(game, line, counts);
		if (result == -1)
			return (-1);
		if (result == 2)
			break ;
		line = read_line(fd);
	}
	if (counts[0] != 1 || counts[1] != 1)
		return (-1);
	return (0);
}
