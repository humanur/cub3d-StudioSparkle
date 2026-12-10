/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sedemir <sedemir@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 13:32:10 by amsagman          #+#    #+#             */
/*   Updated: 2026/01/13 12:58:12 by sedemir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_BONUS_H
# define CUB3D_BONUS_H

# include "minilibx-linux/mlx.h"
# include "libft/libft.h"
# include <stdbool.h>

# define ERR_MLX_INIT "MLX initialization failed"
# define ERR_MAP_PARSE "Failed to parse map file"
# define ERR_MAP_INVALID "Invalid map"
# define ERR_WINDOW_CREATE "Failed to create window"
# define ERR_IMAGE_CREATE "Failed to create image"
# define ERR_MEMORY_ALLOC "Memory allocation failed"
# define ERR_FILE_OPEN "Failed to open file"
# define ERR_FILE_READ "Failed to read file"

# define WIDTH 1280
# define HEIGHT 720
# define BLOCK 64
# define MOUSE_SENSITIVITY 0.001
# define MINIMAP_SCALE 10
# define MINIMAP_OFFSET_X 20
# define MINIMAP_OFFSET_Y 20
# define W 119
# define A 97
# define S 115
# define D 100
# define LEFT 65361
# define RIGHT 65363
# define ESC 65307
# define M 109
# define X_EVENT_CLOSE 17
# define TEX_N 0
# define TEX_S 1
# define TEX_E  2
# define TEX_W  3
# define PI 3.14159265359
# define VERY_LARGE_DIST 999999

typedef struct s_hit
{
	float	x;
	float	y;
}	t_hit;

typedef struct s_rect
{
	int	x;
	int	y;
	int	size;
	int	color;
}	t_rect;

typedef struct s_wall_data
{
	int		column;
	int		starty;
	int		end;
	float	height;
}	t_wall_data;

typedef struct s_move_data
{
	float	speed;
	float	cos_a;
	float	sin_a;
	float	*new_x;
	float	*new_y;
}	t_move_data;

typedef struct s_tex_data
{
	int		bpp;
	int		size_line;
	int		endian;
	char	*tex_data;
	int		tex_y;
	int		color;
}	t_tex_data;

typedef struct s_map_data
{
	int		vars[2];
	size_t	max_width;
	int		map_started;
}	t_map_data;

typedef struct s_game	t_game;

typedef struct s_player
{
	float	x;
	float	y;
	float	angle;
	bool	key_up;
	bool	key_down;
	bool	key_left;
	bool	key_right;
	bool	left_rot;
	bool	right_rot;
	int		mouse_active;
	t_game	*game;

}	t_player;

typedef struct s_ray_cast
{
	float	ray_dir_x;
	float	ray_dir_y;
	int		map_x;
	int		map_y;
	float	delta_dist_x;
	float	delta_dist_y;
	float	side_dist_x;
	float	side_dist_y;
	int		step_x;
	int		step_y;
	int		side;
}	t_ray_cast;

typedef struct s_game
{
	void		*mlx;
	void		*win;
	void		*img;
	char		*data;
	int			bpp;
	int			size_line;
	int			endian;
	char		**map;
	int			map_width;
	int			map_height;
	int			floor_color;
	int			ceiling_color;
	void		*textures[4];
	char		*no;
	char		*so;
	char		*ea;
	char		*we;
	int			tex_id;
	int			tex_x;
	t_player	player;

}	t_game;

//clean_and_close.c
void	cleanup_and_exit(t_game *game, char *error_msg);
int		close_window(t_game *game);
void	clear_image(t_game *game);
// game.c
void	init_game(t_game *game, char *map_file);
void	init_player_keys(t_player *player);
int		draw_loop(t_game *game);
//key_control.c
int		key_press(int keycode, t_player *player);
int		key_release(int keycode, t_player *player);
//main.c
void	init_mlx_window(t_game *game);
//touch.c
bool	touch(float px, float py, t_game *game);
//move_player.c - player_utils.c
void	handle_rotation(t_player *player);
void	move_player(t_player *player, t_game *game);
//raycast.c
t_hit	cast_ray_dda(t_player *player, t_game *game, float ray_angle);
float	dist_fix(float dx, float dy, float player_angle);
float	distance(float x, float y);
float	calc_perp_dist(t_ray_cast *ray);
void	calculate_texture_mapping(t_ray_cast *ray, t_player *player,
			float perp_wall_dist, t_game *game);
//render.c
void	put_pixel(int x, int y, int color, t_game *game);
void	draw_line(t_player *player, t_game *game, float angle, int column);
void	render_3d_view(t_game *game);
//minimap.c
void	render_minimap(t_game *game);
void	get_map_dims(t_game *game, int *w, int *h);
bool	is_colliding(t_game *g, double cx, double cy, double r);
//mouse_handler.c
void	mouse_toggle_handler(t_player *player);
int		mouse_handler(int x, int y, t_game *game);
//parsing.c
int		validate_map(t_game *game, t_player *player);
int		parse_map_file(t_game *game, char *filename);
int		parse_color_line(char *line, int *color);
char	*read_line(int fd);
int		count_lines(char *filename);
int		parse_floor_ceiling(t_game *game, int fd);
int		parse_textures(t_game *game, int fd);
int		check_duplicate(char *line, int fd);
int		is_valid_char(char c);
int		check_walls(t_game *game, int y, int x);
int		check_surrounding(t_game *game, int y, int x);
int		read_map_grid(t_game *game, int fd);
int		is_map_line(char *line);
int		process_map_line(char *line, t_game *game, int *vars, size_t *mw);

#endif