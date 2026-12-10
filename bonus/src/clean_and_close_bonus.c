/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_and_close_bonus.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sedemir <sedemir@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 22:07:52 by amsagman          #+#    #+#             */
/*   Updated: 2026/01/08 13:01:40 by sedemir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d_bonus.h"
#include <stdlib.h>

void	cleanup_and_exit(t_game *game, char *error_msg)
{
	int	i;

	ft_putstr_fd("Error\n", 2);
	ft_putstr_fd(error_msg, 2);
	ft_putstr_fd("\n", 2);
	i = 0;
	while (i < 4)
	{
		if (game->textures[i])
			mlx_destroy_image(game->mlx, game->textures[i]);
		i++;
	}
	if (game->mlx)
	{
		mlx_destroy_display(game->mlx);
		free(game->mlx);
	}
	clear_garbage();
	exit(1);
}

int	close_window(t_game *game)
{
	int	i;

	if (game->img)
		mlx_destroy_image(game->mlx, game->img);
	i = 0;
	while (i < 4)
	{
		if (game->textures[i])
			mlx_destroy_image(game->mlx, game->textures[i]);
		i++;
	}
	if (game->win)
		mlx_destroy_window(game->mlx, game->win);
	if (game->mlx)
	{
		mlx_destroy_display(game->mlx);
		free(game->mlx);
	}
	clear_garbage();
	exit(0);
}

void	clear_image(t_game *game)
{
	ft_memset(game->data, 0, game->size_line * HEIGHT);
}
