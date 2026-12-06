/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/13 11:01:51 by sal-bost          #+#    #+#             */
/*   Updated: 2026/07/13 11:02:02 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include "../Libft/libft.h"
# include "../mlx/mlx.h"
# include <sys/types.h>
# include <sys/stat.h>
# include <fcntl.h>
# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include <errno.h>
# include <math.h>
# include <sys/time.h>
# include "struct.h"

/*--🎀 Constants 🎀--*/
# define TEX_WIDTH   64
# define TEX_HEIGHT  64

# define SCREEN_W    1280
# define SCREEN_H    720
# define MOVE_SPEED  0.05
# define ROT_SPEED   0.03
# define KEY_W 119 
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# define KEY_ESC 65307
# define KEY_X 120
# define KEY_LEFT 65361
# define KEY_RIGHT 65363
# define NO 0
# define SO 1
# define WE 2
# define EA 3
# define F  4
# define C  5
# define CENTER 0.5
# define SUCCESS 0
# define FAILED 1

/*--🎀 Colors 🎀--*/
/*--🎀 Aesthetic Pink Palette for C 🎀--*/
# define PINK_BABY   "\033[38;2;255;192;203m"
# define PINK_PASTEL "\033[38;2;255;182;193m"
# define PINK_HOT    "\033[38;2;255;105;180m"
# define PINK_DEEP   "\033[38;2;255;20;147m"
# define PINK_MEDIUM "\033[38;2;255;140;170m"
# define PINK_BOLD   "\033[1;38;2;255;105;180m"
# define RESET       "\033[0m"

/*--🎀 utils 🎀--*/
void	print_error(char *message);

/*--🎀 Cleanup Functions 🎀--*/
void	printerror_cleanup(t_game *game, char *msg);
void	map_free(char **map);
void	game_exit_cleanup(t_game *game, int exit_status);

/*-- 🎀 Parsing and validation 🎀--*/
char	**split_map_lines(t_game *game, char *s);
void	check_map_line_chars(t_game *game, char *line);
int		is_map_char(char c);
void	parse_map(t_game *game, char **lines);
void	parse_texture(t_game *game, char *line, int type);
int		parse(t_game *game, char *file_path);
char	*skip_whitespace(char *line);
void	map_collection(t_game *game, char **map_lines);
int		validate_map(t_game *game);
void	parse_color(t_game *game, char *line, int type);
void	set_player_direction(t_game *game, char cell);
int		count_commas(char *str);
void	validate_texture_file(t_game *game, char *exact_path);
/*-- 🎀 Game Initialization & Engine 🎀--*/
void	launch_game(t_game *game);
int		render_frame(t_game *game);
void	raycasting(t_game *game, int x);
void	my_mlx_pixel_put(t_texture *img, int x, int y, int color);
int		get_pixel_from_texture(t_game *game, int tex_x, int tex_y);
void	calculate_tex_x(t_game *game, int *tex_x);
void	render_column_pixels(t_game *game, int x, int line_h, int tex_x);
void	move_player(t_game *game);
int		key_press(int keycode, t_game *game);
int		key_release(int keycode, t_game *game);
void	rotate_left(t_game *game, double rot);
void	rotate_right(t_game *game, double rot);
int		is_wall(t_game *game, double x, double y);
void	move_a(t_game *game, double move);
void	move_s(t_game *game, double move);
void	move_w(t_game *game, double move);
void	move_d(t_game *game, double move);

#endif
