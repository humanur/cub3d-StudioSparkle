/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sedemir <sedemir@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 20:19:40 by amsagman          #+#    #+#             */
/*   Updated: 2026/01/13 13:03:06 by sedemir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d_bonus.h"
#include <stdlib.h>

void	init_mlx_window(t_game *game)
{
	game->win = mlx_new_window(game->mlx, WIDTH, HEIGHT, "Cub3D");
	if (!game->win)
		cleanup_and_exit(game, ERR_WINDOW_CREATE);
	game->img = mlx_new_image(game->mlx, WIDTH, HEIGHT);
	if (!game->img)
		cleanup_and_exit(game, ERR_IMAGE_CREATE);
	game->data = mlx_get_data_addr(game->img, &game->bpp,
			&game->size_line, &game->endian);
	mlx_put_image_to_window(game->mlx, game->win, game->img, 0, 0);
}

int	valid_cub(char **argv)
{
	int	ext_len;

	ext_len = ft_strlen(argv[1]);
	if (ext_len < 5 || argv[1][ext_len - 1] != 'b'
		|| argv[1][ext_len - 2] != 'u' || argv[1][ext_len - 3] != 'c'
		|| argv[1][ext_len - 4] != '.' || argv[1][ext_len - 5] == '/')
	{
		ft_putstr_fd("Error\nThe file extension is incorrect\n", 2);
		exit(1);
	}
	return (0);
}

static void	setup_hooks(t_game *game)
{
	mlx_hook(game->win, 2, 1L << 0, key_press, &game->player);
	mlx_hook(game->win, 3, 1L << 1, key_release, &game->player);
	mlx_hook(game->win, 6, 1L << 6, mouse_handler, game);
	mlx_hook(game->win, X_EVENT_CLOSE, 0, close_window, game);
	mlx_loop_hook(game->mlx, draw_loop, game);
}

int	main(int argc, char **argv)
{
	t_game	game;
	int		i;

	if (argc != 2)
	{
		ft_putstr_fd("Error\nUsage: ./cub3D_bonus <map.cub>\n", 2);
		return (1);
	}
	valid_cub(argv);
	ft_memset(&game, 0, sizeof(t_game));
	i = 0;
	while (i < 4)
	{
		game.textures[i] = NULL;
		i++;
	}
	init_game(&game, argv[1]);
	init_player_keys(&game.player);
	game.player.game = &game;
	game.player.mouse_active = 0;
	setup_hooks(&game);
	mlx_loop(game.mlx);
	return (0);
}
