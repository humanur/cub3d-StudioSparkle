/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sedemir <sedemir@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 22:04:52 by amsagman          #+#    #+#             */
/*   Updated: 2025/12/15 13:02:52 by sedemir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d_bonus.h"

void	init_game(t_game *game, char *map_file)
{
	int	w;
	int	h;

	game->mlx = mlx_init();
	if (!game->mlx)
		cleanup_and_exit(game, ERR_MLX_INIT);
	if (parse_map_file(game, map_file) == -1)
		cleanup_and_exit(game, ERR_MAP_PARSE);
	if (validate_map(game, &game->player) == -1)
		cleanup_and_exit(game, ERR_MAP_INVALID);
	game->textures[TEX_N] = mlx_xpm_file_to_image(game->mlx, game->no, &w, &h);
	if (!game->textures[TEX_N])
		cleanup_and_exit(game, "North texture could not upload!");
	game->textures[TEX_S] = mlx_xpm_file_to_image(game->mlx, game->so, &w, &h);
	if (!game->textures[TEX_S])
		cleanup_and_exit(game, "South texture could not upload!");
	game->textures[TEX_E] = mlx_xpm_file_to_image(game->mlx, game->ea, &w, &h);
	if (!game->textures[TEX_E])
		cleanup_and_exit(game, "East texture could not upload!");
	game->textures[TEX_W] = mlx_xpm_file_to_image(game->mlx, game->we, &w, &h);
	if (!game->textures[TEX_W])
		cleanup_and_exit(game, "West texture could not upload!");
	init_mlx_window(game);
}

void	init_player_keys(t_player *player)
{
	player->key_up = false;
	player->key_down = false;
	player->key_left = false;
	player->key_right = false;
	player->left_rot = false;
	player->right_rot = false;
}

int	draw_loop(t_game *game)
{
	move_player(&game->player, game);
	clear_image(game);
	render_3d_view(game);
	render_minimap(game);
	mlx_put_image_to_window(game->mlx, game->win, game->img, 0, 0);
	return (0);
}
