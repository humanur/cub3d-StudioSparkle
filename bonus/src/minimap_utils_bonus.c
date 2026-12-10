/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap_utils_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sedemir <sedemir@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/11 16:03:40 by amsagman          #+#    #+#             */
/*   Updated: 2025/12/15 13:03:19 by sedemir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d_bonus.h"

void	get_map_dims(t_game *game, int *w, int *h)
{
	int	y;
	int	len;

	y = 0;
	*w = 0;
	while (game->map[y])
	{
		len = ft_strlen(game->map[y]);
		if (len > *w)
			*w = len;
		y++;
	}
	*h = y;
}
