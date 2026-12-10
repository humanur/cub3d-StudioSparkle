/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_color_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amsagman <amsagman@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 00:00:00 by amsagman          #+#    #+#             */
/*   Updated: 2025/12/15 14:37:53 by amsagman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <../../includes/cub3d_bonus.h>

static int	get_next_value(char *line, int *i, int *val, int is_last)
{
	if (!ft_isdigit(line[*i]))
		return (-1);
	*val = ft_atoi(&line[*i]);
	while (line[*i] && ft_isdigit(line[*i]))
		(*i)++;
	if (is_last)
	{
		if (line[*i] != '\0' && line[*i] != '\n')
			return (-1);
	}
	else
	{
		if (line[*i] != ',')
			return (-1);
		(*i)++;
	}
	return (0);
}

static int	extract_rgb_values(char *line, int *r, int *g, int *b)
{
	int	i;

	i = 0;
	while (line[i] && line[i] != ' ' && line[i] != '\t')
		i++;
	while (line[i] && (line[i] == ' ' || line[i] == '\t'))
		i++;
	if (get_next_value(line, &i, r, 0) == -1)
		return (-1);
	if (get_next_value(line, &i, g, 0) == -1)
		return (-1);
	if (get_next_value(line, &i, b, 1) == -1)
		return (-1);
	return (0);
}

int	parse_color_line(char *line, int *color)
{
	int	r;
	int	g;
	int	b;

	if (extract_rgb_values(line, &r, &g, &b) == -1)
		return (-1);
	if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255)
		return (-1);
	*color = (r << 16) | (g << 8) | b;
	return (0);
}
