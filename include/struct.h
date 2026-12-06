/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   struct.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/01 10:04:05 by sal-bost          #+#    #+#             */
/*   Updated: 2026/07/12 15:02:21 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef STRUCT_H
# define STRUCT_H

typedef struct s_texture
{
	void	*img;
	char	*addr;
	int		width;
	int		height;
	int		bpp;
	int		line_len;
	int		line_ints;
	int		endian;
}	t_texture;

typedef struct s_barbie_h
{
	double	pos_x;
	double	pos_y;
	double	dir_x;
	double	dir_y;
	double	c_x;
	double	c_y;
}	t_barbie_h;

typedef struct s_map
{
	char	**grid;
	int		width;
	int		height;
	int		x;
	int		y;
	char	*texture_path[4];
	int		floor;
	int		ceiling;
}	t_map;

typedef struct s_raycasting
{
	double	r_dirx;
	double	r_diry;
	int		map_x;
	int		map_y;
	double	side_distx;
	double	side_disty;
	double	delta_distx;
	double	delta_disty;
	double	wall_dist;
	int		stepx;
	int		stepy;
	int		side;
}	t_ray;

typedef struct s_keys
{
	int	w;
	int	a;
	int	s;
	int	d;
	int	left;
	int	right;
}	t_keys;

typedef struct s_game
{
	void		*mlx;
	void		*win;
	t_texture	screen_buffer;
	t_barbie_h	barbie_h;
	t_map		map;
	t_texture	wall_texture[4];
	t_ray		ray;
	t_keys		keys;
	char		**lines;
}	t_game;

#endif
