/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_mlx.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/13 11:02:30 by sal-bost          #+#    #+#             */
/*   Updated: 2026/07/13 11:02:31 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	load_textures(t_game *game)
{
	int	i;

	i = -1;
	while (++i < 4)
	{
		game->wall_texture[i].img = mlx_xpm_file_to_image(game->mlx,
				game->map.texture_path[i], &game->wall_texture[i].width,
				&game->wall_texture[i].height);
		if (!game->wall_texture[i].img)
			return (FAILED);
		game->wall_texture[i].addr = (char *)mlx_get_data_addr(
				game->wall_texture[i].img, &game->wall_texture[i].bpp,
				&game->wall_texture[i].line_len, &game->wall_texture[i].endian);
		if (!game->wall_texture[i].addr)
			return (FAILED);
	}
	return (SUCCESS);
}

int	game_exit(t_game *game)
{
	game_exit_cleanup(game, SUCCESS);
	return (SUCCESS);
}

int	render_frame(t_game *game)
{
	int	x;

	move_player(game);
	x = 0;
	while (x < SCREEN_W)
	{
		raycasting(game, x);
		x++;
	}
	mlx_put_image_to_window(game->mlx, game->win,
		game->screen_buffer.img, 0, 0);
	return (SUCCESS);
}

void	launch_game(t_game *game)
{
	game->mlx = mlx_init();
	if (!game->mlx)
		printerror_cleanup(game, "MLX initialization failed!");
	game->win = mlx_new_window(game->mlx, SCREEN_W, SCREEN_H, "BARBIE");
	if (!game->win)
		printerror_cleanup(game, "Window creation failed!");
	if (load_textures(game) == FAILED)
		printerror_cleanup(game, "Failed to load XPM texture!");
	game->screen_buffer.img = mlx_new_image(game->mlx, SCREEN_W, SCREEN_H);
	if (!game->screen_buffer.img)
		printerror_cleanup(game, "Screen buffer creation failed!");
	game->screen_buffer.addr = mlx_get_data_addr(game->screen_buffer.img,
			&game->screen_buffer.bpp, &game->screen_buffer.line_len,
			&game->screen_buffer.endian);
	if (!game->screen_buffer.addr)
		printerror_cleanup(game, "Screen-buffer data access failed!");
	mlx_hook(game->win, 17, 0, game_exit, game);
	mlx_hook(game->win, 2, 1L << 0, key_press, game);
	mlx_hook(game->win, 3, 1L << 1, key_release, game);
	mlx_loop_hook(game->mlx, render_frame, game);
	mlx_loop(game->mlx);
}
