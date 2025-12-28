/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maram <maram@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 11:48:38 by maabdulr          #+#    #+#             */
/*   Updated: 2025/12/26 22:11:01 by maram            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include "get_next_line/get_next_line.h"
# include "libft/libft.h"

// Cross-platform MLX include
# ifdef __APPLE__
#  include "mlx_mac/mlx.h"
# else
#  include "mlx_linux/mlx.h"
# endif

# include <fcntl.h>
# include <math.h>
# include <float.h>
# include <limits.h>
# include <stdio.h> 
# include <stdlib.h>
# include <unistd.h>

# define WIN_W 1024
# define WIN_H 768
# define MAX_BYTES 102400

# define EL_NO 0
# define EL_SO 1
# define EL_WE 2
# define EL_EA 3
# define EL_F  4
# define EL_C  5

// Cross-platform key codes
# ifdef __APPLE__

// macOS key codes
#  define KEY_W 13
#  define KEY_A 0
#  define KEY_S 1
#  define KEY_D 2
#  define KEY_LEFT 124
#  define KEY_RIGHT 123
#  define KEY_ESC 53

# else

// Linux key codes
#  define KEY_W 119
#  define KEY_A 97
#  define KEY_S 115
#  define KEY_D 100
#  define KEY_LEFT 65361
#  define KEY_RIGHT 65363
#  define KEY_ESC 65307
# endif

# define MOVE_SPEED 0.10
# define ROT_SPEED 0.15

typedef struct s_el_count
{
	int		no;
	int		so;
	int		we;
	int		ea;
	int		f;
	int		c;
}			t_el_count;

typedef struct s_map
{
	char		**map;
	int			w;
	int			h;
}				t_map;

typedef struct s_parse
{
	t_el_count	el;
	t_map		map;
	char		*tex_no;
	char		*tex_so;
	char		*tex_we;
	char		*tex_ea;
	int			floor_color;
	int			ceiling_color;
}				t_parse;

typedef struct s_player
{
	float		x;
	float		y;
	float		dir_x;
	float		dir_y;
	float		plane_x;
	float		plane_y;
}				t_player;

typedef struct s_texture
{
	void		*img;
	char		*addr;
	int			width;
	int			height;
	int			bpp;
	int			line_len;
	int			endian;
}				t_texture;

typedef struct s_game
{
	t_map		map;
	t_player	player;
	void		*mlx;
	void		*window;
	void		*img;
	char		*img_addr;
	int			bpp;
	int			line_len;
	int			endian;
	int			floor_color;
	int			ceiling_color;
	t_texture	tex_north;
	t_texture	tex_south;
	t_texture	tex_east;
	t_texture	tex_west;
	char		*tex_no_path;
	char		*tex_so_path;
	char		*tex_ea_path;
	char		*tex_we_path;
}				t_game;

typedef struct s_ray
{
	double		camera_x;
	double		ray_dir_x;
	double		ray_dir_y;
	int			map_x;
	int			map_y;
	double		side_dist_x;
	double		side_dist_y;
	double		delta_dist_x;
	double		delta_dist_y;
	int			step_x;
	int			step_y;
	int			draw_start;
	int			draw_end;
	int			line_height;
	int			hit;
	int			side;
	int			tex_x;
}				t_ray;

//heper
int				error_msg(char *msg);
int				free_textures(t_parse *parser);
void			free_map(char **array);
void			cleanup_parser(t_parse *parser);

//cleanup_game
void			cleanup_game(t_game *game);
void			destroy_textures(t_game *game);

//Parse
int				check_args(int ac, char **av);
int				check_file(char *file);
int				parse(char *av, t_parse *parser);

//elements_parse
int				parse_elements(int fd, t_parse *parser);
int				check_element(int value, char *msg);

//elements_validate
int				process_element(int type, t_el_count *el);
int				get_element_type(char *line, int i);
int				all_elements_present(t_el_count *el);
char			*extract_texture_path(char *value);

//line_parse
int				process_line(char *line, t_parse *parser);

//color_parse
int				parse_color(char *value, int *out_color);

//texture_parse
int				skip_spaces(char *value, int *i);
int				parse_texture(char *value);

//map_parse
int				parse_map(char *path, t_parse *parser);

//map_load
int				line_len(char *line);
int				count_map(int fd, t_parse *parser);
int				store_map(int fd, t_parse *parser);

//map_check
int				check_allowed_chars(char **map);
int				is_player(char c);
int				check_player(char **map);
int				is_invalid_neighbor(char **map, int row, int col);

//map_validate
int				validate_map(char **map);

//init_game
int				init_game(t_game *game, t_parse *parser);
int				init_mlx(t_game *game);
int				load_textures(t_game *game);

//init_player
void			init_player(t_parse *parser, t_player *player);

//render
int				render_frame(t_game *game);
void			render_floor_ceiling(t_game *game);
void			render_walls(t_game *game);
void			init_ray(t_game *game, t_ray *ray, int x);
void			init_ray_steps(t_game *game, t_ray *ray);

//raycasting
int				is_wall(t_game *game, int mx, int my);
void			perform_dda(t_game *game, t_ray *ray);
void			calculate_wall(t_game *game, t_ray *ray);
double			get_perp_wall_dist(t_game *game, t_ray *ray);

//draw_wall
void			draw_wall_stripe(t_game *game, t_ray *ray, int x);

//moves
int				can_move(t_game *game, float new_x, float new_y);
void			move_forward(t_game *game);
void			move_backward(t_game *game);
void			move_left(t_game *game);
void			move_right(t_game *game);

// controls
int				key_press(int keycode, t_game *game);
int				close_window(t_game *game);

#endif