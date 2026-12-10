/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_utils_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sedemir <sedemir@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/11 17:23:36 by sedemir           #+#    #+#             */
/*   Updated: 2026/01/08 12:56:10 by sedemir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <../../includes/cub3d_bonus.h>
#include <fcntl.h>
#include <unistd.h>

int	is_valid_char(char c)
{
	if (c == '0' || c == '1' || c == ' ')
		return (1);
	if (c == 'N' || c == 'S' || c == 'E' || c == 'W')
		return (1);
	return (0);
}

int	count_lines(char *filename)
{
	int		fd;
	int		count;
	char	buffer[1];

	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (-1);
	count = 0;
	while (read(fd, buffer, 1) > 0)
	{
		if (buffer[0] == '\n')
			count++;
	}
	close(fd);
	return (count);
}

char	*read_line(int fd)
{
	char		*line;
	char		buffer[1000];
	int			i;
	ssize_t		rd;

	i = 0;
	while (i < 999)
	{
		rd = read(fd, &buffer[i], 1);
		if (rd <= 0)
			break ;
		if (buffer[i] == '\n')
			break ;
		i++;
	}
	if (i == 0 && rd <= 0)
		return (NULL);
	buffer[i] = '\0';
	line = galloc(sizeof(char) * (i + 1));
	if (!line)
		return (NULL);
	ft_memcpy(line, buffer, i + 1);
	return (line);
}

static int	check_texture_identifier(char *line)
{
	while (*line && ft_isspace(*line))
		line++;
	if ((line[0] == 'N' && line[1] == 'O')
		|| (line[0] == 'S' && line[1] == 'O')
		|| (line[0] == 'E' && line[1] == 'A')
		|| (line[0] == 'W' && line[1] == 'E'))
		return (1);
	return (0);
}

int	check_duplicate(char *line, int fd)
{
	line = read_line(fd);
	while (line)
	{
		if (check_texture_identifier(line))
			return (-1);
		line = read_line(fd);
	}
	return (0);
}
