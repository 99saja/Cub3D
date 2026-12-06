/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/01 10:08:25 by sal-bost          #+#    #+#             */
/*   Updated: 2026/07/01 10:08:27 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	draw_wall_column(t_game *game, int x)
{
	int	line_height;
	int	tex_x;

	if (game->ray.wall_dist <= 0.0001)
		game->ray.wall_dist = 0.0001;
	line_height = (int)(SCREEN_H / game->ray.wall_dist);
	if (line_height <= 0)
		line_height = 1;
	calculate_tex_x(game, &tex_x);
	render_column_pixels(game, x, line_height, tex_x);
}

void	init_dda(t_game *game)
{
	if (game->ray.r_dirx < 0)
	{
		game->ray.stepx = -1;
		game->ray.side_distx = (game->barbie_h.pos_x - game->ray.map_x)
			* game->ray.delta_distx;
	}
	else
	{
		game->ray.stepx = 1;
		game->ray.side_distx = (game->ray.map_x + 1.0 - game->barbie_h.pos_x)
			* game->ray.delta_distx;
	}
	if (game->ray.r_diry < 0)
	{
		game->ray.stepy = -1;
		game->ray.side_disty = (game->barbie_h.pos_y - game->ray.map_y)
			* game->ray.delta_disty;
	}
	else
	{
		game->ray.stepy = 1;
		game->ray.side_disty = (game->ray.map_y + 1.0 - game->barbie_h.pos_y)
			* game->ray.delta_disty;
	}
}

void	perform_dda(t_game *game)
{
	int	hit;

	hit = 0;
	while (!hit)
	{
		if (game->ray.side_distx < game->ray.side_disty)
		{
			game->ray.side_distx += game->ray.delta_distx;
			game->ray.map_x += game->ray.stepx;
			game->ray.side = 0;
		}
		else
		{
			game->ray.side_disty += game->ray.delta_disty;
			game->ray.map_y += game->ray.stepy;
			game->ray.side = 1;
		}
		if (game->ray.map_x < 0 || game->ray.map_x >= game->map.width
			|| game->ray.map_y < 0 || game->ray.map_y >= game->map.height)
			break ;
		if (game->map.grid && game->map.grid[game->ray.map_y]
			&& game->map.grid[game->ray.map_y][game->ray.map_x] == '1')
			hit = 1;
	}
}

void	raycasting(t_game *game, int x)
{
	double	camera_x;

	camera_x = 2 * x / (double)SCREEN_W - 1;
	game->ray.r_dirx = game->barbie_h.dir_x + game->barbie_h.c_x * camera_x;
	game->ray.r_diry = game->barbie_h.dir_y + game->barbie_h.c_y * camera_x;
	game->ray.map_x = (int)game->barbie_h.pos_x;
	game->ray.map_y = (int)game->barbie_h.pos_y;
	if (game->ray.r_dirx == 0)
		game->ray.delta_distx = 1e30;
	else
		game->ray.delta_distx = fabs(1.0 / game->ray.r_dirx);
	if (game->ray.r_diry == 0)
		game->ray.delta_disty = 1e30;
	else
		game->ray.delta_disty = fabs(1.0 / game->ray.r_diry);
	init_dda(game);
	perform_dda(game);
	if (game->ray.side == 0)
		game->ray.wall_dist = game->ray.side_distx - game->ray.delta_distx;
	else
		game->ray.wall_dist = game->ray.side_disty - game->ray.delta_disty;
	draw_wall_column(game, x);
}
