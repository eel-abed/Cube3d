/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mafourni <mafourni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/27 14:30:29 by eel-abed          #+#    #+#             */
/*   Updated: 2025/09/26 15:17:01 by mafourni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include "../lib/Get_next_line/get_next_line.h"
# include "../lib/LIBFT_WITH_BONUS-master/libft.h"
# include "../lib/minilibx-linux/mlx.h"
# include <fcntl.h>
# include <math.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

# define WINDOW_WIDTH 1920
# define WINDOW_HEIGHT 1080
# define TILE_SIZE 64
# define ROTATE_SPEED 0.03
# define MOVE_SPEED 0.03

# define KEY_ESC 65307
# define KEY_W 119
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# define KEY_LEFT 65361
# define KEY_RIGHT 65363

typedef struct s_player
{
	double		x;
	double		y;
	double		dir_x;
	double		dir_y;
	double		plane_x;
	double		plane_y;
	char		orientation;
}				t_player;

typedef struct s_map
{
	char		**grid;
	int			width;
	int			height;
	char		*no_texture;
	char		*so_texture;
	char		*we_texture;
	char		*ea_texture;
	int			floor_color;
	int			ceiling_color;
}				t_map;

typedef struct s_texture
{
	void		*img;
	char		*data;
	int			width;
	int			height;
	int			bpp;
	int			size_line;
	int			endian;
}				t_texture;

typedef struct s_ray
{
	double		camera_x;
	double		ray_dir_x;
	double		ray_dir_y;
	int			map_x;
	int			map_y;
	double		delta_dist_x;
	double		delta_dist_y;
	double		side_dist_x;
	double		side_dist_y;
	int			step_x;
	int			step_y;
	int			hit;
	int			side;
	double		perp_wall_dist;
	int			line_height;
	int			draw_start;
	int			draw_end;
}				t_ray;

typedef struct s_keys
{
	int			w;
	int			a;
	int			s;
	int			d;
	int			left;
	int			right;
	int			esc;
}				t_keys;

typedef struct s_game
{
	void		*mlx;
	void		*win;
	void		*img;
	char		*img_data;
	int			bpp;
	int			size_line;
	int			endian;
	t_player	player;
	t_map		map;
	t_texture	textures[4];
	t_keys		keys;
}				t_game;

int				parse_map(t_game *game, char *file_path);
int				parse_textures_and_colors(t_game *game, int fd);
int				parse_texture(char **dest, char *line);
int				extract_texture_identifier(char *trimmed_line,
					char **identifier, char **path_start);
int				process_texture_assignment(char **dest, char *identifier,
					char *texture_path);
int				validate_texture_file(char *path);
int				parse_color(char *line, int *color_dest);
void			convert_spaces_to_zeros(char *line);
int				parse_map_grid(t_game *game, int fd, char *file_path);
int				validate_map(t_game *game);
int				validate_chars(t_game *game);
int				validate_walls(t_game *game);
int				is_valid_char(char c);
int				is_surrounded_by_walls(t_game *game, int y, int x);
int				check_file_extension(char *filename);
int				open_map_file(char *file_path);
int				is_map_line(char *line);
void			ft_free_tab(char **tab);
char			*trim_whitespace(char *str);
int				is_empty_line(char *line);
void			init_game(t_game *game);
void			clean_exit(t_game *game, int status);
int				handle_keypress(int keycode, t_game *game);
int				handle_keyrelease(int keycode, t_game *game);
int				handle_close(t_game *game);
void			process_continuous_input(t_game *game);
int				validate_file_and_open(char *file_path);
int				process_map_data(t_game *game, int fd, char *file_path);
int				init_graphics(t_game *game);
int				load_textures(t_game *game);
int				render_frame(t_game *game);
void			cast_rays(t_game *game);
void			cast_single_ray(t_game *game, t_ray *ray, int x);
void			calculate_ray_direction(t_game *game, t_ray *ray, int x);
void			calculate_step_and_side_dist(t_game *game, t_ray *ray);
void			dda(t_game *game, t_ray *ray);
void			calculate_wall_distance(t_game *game, t_ray *ray);
void			calculate_line_height(t_ray *ray);
void			draw_textured_line(t_game *game, t_ray *ray, int x);
void			initialize_map_data(t_game *game);
int				read_texture_lines(t_game *game, int fd, int *textures_found);
void			pixel_put_img(t_game *game, int x, int y, int color);
int				get_texture_color(t_game *game, t_ray *ray, int y);
void			init_player_direction(t_game *game);
int				read_map_lines(t_game *game, int fd, int map_lines,
					int *max_width);
int				process_line_reading(t_game *game, char *line, int *vars,
					int map_lines);
int				count_map_lines(int fd);
int				process_rgb_conversion(char *rgb_str, int *color_dest);
int				parse_split_validation(char **split);
int				allocate_map_memory(t_game *game, int map_lines);
void			move_player(t_game *game, double move_x, double move_y);
void			rotate_player(t_game *game, double angle);
int				is_valid_position(t_game *game, double x, double y);
void			init_player_dir_vector(t_game *game);
void			init_camera_plane(t_game *game);
int				process_map_reading_loop(t_game *game, int fd, int *vars,
					int map_lines);
void			init_player_direction(t_game *game);
void			cast_single_ray(t_game *game, t_ray *ray, int x);
int				validate_and_process_texture(char **split, char **dest);
int				read_map_lines(t_game *game, int fd, int map_lines,
					int *max_width);
int				validate_split_format(char **split, char *line);
int				is_player_char(char c);
int				is_playable_char(char c);
int				validate_row_chars(t_game *game, int i, int *player_count);
int				check_boundaries(t_game *game, int y, int x);
int				check_adjacent_spaces(t_game *game, int y, int x);
int				validate_no_isolated_walls(t_game *game);
void			flood_fill_mark_connected(t_game *game, char **visited, int y,
					int x);
void			cleanup_get_next_line(void);
int				initialize_game(t_game *game);
void			setup_hooks_and_run(t_game *game);
void			free_visited_array(char **visited, int height);
int				check_isolated_walls(t_game *game, char **visited);
void			mark_connected_walls(t_game *game, char **visited);
char			**allocate_visited_array(t_game *game);
void			flood_fill_mark_connected(t_game *game, char **visited, int y,
					int x);
int				is_wall_adjacent_to_playable(t_game *game, int i, int j);
int				is_valid_char(char c);
int				is_surrounded_by_walls(t_game *game, int y, int x);
int				validate_no_isolated_walls(t_game *game);
char			*clean_rgb_string(char *rgb_part);
char			*extract_rgb_part(char *trimmed_line, char **identifier);
int				is_empty_line(char *line);
char			*trim_whitespace(char *str);
void			ft_free_tab(char **tab);
int				process_ea_texture(t_game *game, char *trimmed_line,
					int *textures_found);
int				process_floor_color(t_game *game, char *trimmed_line,
					int *textures_found);
int				process_ceiling_color(t_game *game, char *trimmed_line,
					int *textures_found);
int				process_no_texture(t_game *game, char *trimmed_line,
					int *textures_found);
int				process_so_texture(t_game *game, char *trimmed_line,
					int *textures_found);
int				process_we_texture(t_game *game, char *trimmed_line,
					int *textures_found);
int				process_texture_line(t_game *game, char *line,
					int *textures_found);
int				process_remaining_elements(t_game *game, char *line,
					int *textures_found);
#endif
