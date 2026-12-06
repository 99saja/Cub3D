/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_wall.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/01 10:08:48 by sal-bost          #+#    #+#             */
/*   Updated: 2026/07/01 10:08:49 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	my_mlx_pixel_put(t_texture *img, int x, int y, int color)
{
	char	*dst;

	if (!img || !img->addr)
		return ;
	if (x < 0 || x >= SCREEN_W || y < 0 || y >= SCREEN_H)
		return ;
	dst = img->addr + (y * img->line_len + x * (img->bpp / 8));
	*(unsigned int *)dst = color;
}

int	get_pixel_from_texture(t_game *game, int tex_x, int tex_y)
{
	char	*dst;
	int		tex_index;

	if (game->ray.side == 0)
	{
		if (game->ray.r_dirx > 0)
			tex_index = EA;
		else
			tex_index = WE;
	}
	else
	{
		if (game->ray.r_diry > 0)
			tex_index = SO;
		else
			tex_index = NO;
	}
	if (tex_x < 0 || tex_x >= TEX_WIDTH || tex_y < 0 || tex_y >= TEX_HEIGHT)
		return (0x000000);
	if (!game->wall_texture[tex_index].addr)
		return (0x000000);
	dst = game->wall_texture[tex_index].addr
		+ (tex_y * game->wall_texture[tex_index].line_len
			+ tex_x * (game->wall_texture[tex_index].bpp / 8));
	return (*(unsigned int *)dst);
}

void	calculate_tex_x(t_game *game, int *tex_x)
{
	double	wall_x;

	if (game->ray.side == 0)
		wall_x = game->barbie_h.pos_y + game->ray.wall_dist * game->ray.r_diry;
	else
		wall_x = game->barbie_h.pos_x + game->ray.wall_dist * game->ray.r_dirx;
	wall_x -= floor(wall_x);
	*tex_x = (int)(wall_x * (double)TEX_WIDTH);
	if (*tex_x < 0)
		*tex_x = 0;
	if (*tex_x >= TEX_WIDTH)
		*tex_x = TEX_WIDTH - 1;
	if ((game->ray.side == 0 && game->ray.r_dirx < 0)
		|| (game->ray.side == 1 && game->ray.r_diry > 0))
		*tex_x = TEX_WIDTH - *tex_x - 1;
}

static void	draw_textures(t_game *game,
		int x, int bounds[3], double tex_info[2])
{
	int	y;
	int	tex_y;

	y = bounds[0];
	while (y <= bounds[1])
	{
		tex_y = (int)tex_info[1];
		if (tex_y >= TEX_HEIGHT)
			tex_y = TEX_HEIGHT - 1;
		if (tex_y < 0)
			tex_y = 0;
		my_mlx_pixel_put(&game->screen_buffer, x, y,
			get_pixel_from_texture(game, bounds[2], tex_y));
		tex_info[1] += tex_info[0];
		y++;
	}
}

void	render_column_pixels(t_game *game, int x, int line_h, int tex_x)
{
	int		y;
	int		bounds[3];
	double	tex_info[2];

	if (line_h <= 0)
		line_h = 1;
	bounds[0] = fmax(0, -line_h / 2 + SCREEN_H / 2);
	bounds[1] = fmin(SCREEN_H - 1, line_h / 2 + SCREEN_H / 2);
	bounds[2] = tex_x;
	tex_info[0] = 1.0 * TEX_HEIGHT / line_h;
	tex_info[1] = (bounds[0] - SCREEN_H / 2 + line_h / 2) * tex_info[0];
	y = -1;
	while (++y < bounds[0])
		my_mlx_pixel_put(&game->screen_buffer, x, y, game->map.ceiling);
	draw_textures(game, x, bounds, tex_info);
	y = bounds[1];
	while (++y < SCREEN_H)
		my_mlx_pixel_put(&game->screen_buffer, x, y, game->map.floor);
}
