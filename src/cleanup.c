/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/13 11:02:19 by sal-bost          #+#    #+#             */
/*   Updated: 2026/07/13 11:02:20 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	map_free(char **map)
{
	int	i;

	i = 0;
	if (!map)
		return ;
	while (map[i])
	{
		free(map[i]);
		i++;
	}
	free(map);
}

static void	free_pic(t_game *game)
{
	int	i;

	i = 0;
	while (i < 4)
	{
		if (game->mlx && game->wall_texture[i].img)
		{
			mlx_destroy_image(game->mlx, game->wall_texture[i].img);
			game->wall_texture[i].img = NULL;
		}
		if (game->map.texture_path[i])
		{
			free(game->map.texture_path[i]);
			game->map.texture_path[i] = NULL;
		}
		i++;
	}
}

static void	free_maps(t_game *game)
{
	if (game->lines)
	{
		map_free(game->lines);
		game->lines = NULL;
	}
	if (game->map.grid)
	{
		map_free(game->map.grid);
		game->map.grid = NULL;
	}
}

static void	cleanup_mlx(t_game *game)
{
	if (game->mlx && game->screen_buffer.img)
		mlx_destroy_image(game->mlx, game->screen_buffer.img);
	if (game->mlx && game->win)
		mlx_destroy_window(game->mlx, game->win);
	if (game->mlx)
	{
		mlx_destroy_display(game->mlx);
		free(game->mlx);
	}
	game->screen_buffer.img = NULL;
	game->win = NULL;
	game->mlx = NULL;
}

void	game_exit_cleanup(t_game *game, int exit_status)
{
	if (!game)
		exit(exit_status);
	free_pic(game);
	free_maps(game);
	cleanup_mlx(game);
	exit(exit_status);
}
