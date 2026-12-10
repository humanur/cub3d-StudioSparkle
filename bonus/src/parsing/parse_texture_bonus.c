/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_texture_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sedemir <sedemir@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/11 17:20:12 by sedemir           #+#    #+#             */
/*   Updated: 2026/01/08 12:52:40 by sedemir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <../../includes/cub3d_bonus.h>

char	*parse_texture_path(char *line)
{
	char	*path;
	int		i;
	int		j;
	int		len;

	i = 2;
	if (line[i] != ' ')
		return (NULL);
	i++;
	len = 0;
	while (line[i + len] && line[i + len] != '\n')
		len++;
	while (len > 0 && ft_isspace(line[i + len - 1]))
		len--;
	if (len == 0)
		return (NULL);
	path = galloc(sizeof(char) * (len + 1));
	if (!path)
		return (NULL);
	j = 0;
	while (j < len)
		path[j++] = line[i++];
	path[j] = '\0';
	return (path);
}

static int	set_tex(char *line, char **tex, int *cnt)
{
	if (*cnt > 0)
		return (-1);
	*tex = parse_texture_path(line);
	if (!*tex)
		return (-1);
	(*cnt)++;
	return (1);
}

static int	parse_ns_textures(t_game *game, char *line, int *no, int *so)
{
	while (*line && ft_isspace(*line))
		line++;
	if (line[0] == 'N' && line[1] == 'O')
		return (set_tex(line, &game->no, no));
	else if (line[0] == 'S' && line[1] == 'O')
		return (set_tex(line, &game->so, so));
	return (0);
}

static int	parse_ew_textures(t_game *game, char *line, int *ea, int *we)
{
	while (*line && ft_isspace(*line))
		line++;
	if (line[0] == 'E' && line[1] == 'A')
		return (set_tex(line, &game->ea, ea));
	else if (line[0] == 'W' && line[1] == 'E')
		return (set_tex(line, &game->we, we));
	return (0);
}

int	parse_textures(t_game *game, int fd)
{
	char	*line;
	int		cnt[4];
	int		res;

	line = read_line(fd);
	ft_bzero(cnt, sizeof(int) * 4);
	while (line)
	{
		res = parse_ns_textures(game, line, &cnt[0], &cnt[1]);
		if (res == 0)
			res = parse_ew_textures(game, line, &cnt[2], &cnt[3]);
		if (res == -1)
			return (-1);
		if (cnt[0] && cnt[1] && cnt[2] && cnt[3])
			break ;
		line = read_line(fd);
	}
	if (!cnt[0] || !cnt[1] || !cnt[2] || !cnt[3])
		return (-1);
	if (check_duplicate(line, fd) == -1)
		return (-1);
	return (0);
}
