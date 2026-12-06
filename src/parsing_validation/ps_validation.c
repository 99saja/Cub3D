/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps_validation.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/01 10:07:25 by sal-bost          #+#    #+#             */
/*   Updated: 2026/07/01 12:30:47 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	check_map_element(t_game *game, char cell, int *player_count)
{
	if (cell != '0' && cell != '1' && cell != 'N'
		&& cell != 'S' && cell != 'E' && cell != 'W' && cell != ' ')
		printerror_cleanup(game, "Map must contain [1,0,N/W/E/S,' ']");
	if (cell == 'N' || cell == 'W' || cell == 'S' || cell == 'E')
	{
		(*player_count)++;
		if (*player_count > 1)
			printerror_cleanup(game,
				"Map must contain exactly one player position!");
		game->barbie_h.pos_x = game->map.x + CENTER;
		game->barbie_h.pos_y = game->map.y + CENTER;
		set_player_direction(game, cell);
	}
}

static void	wall_check(t_game *game, char cell)
{
	if (cell != '0' && cell != 'N' && cell != 'W'
		&& cell != 'S' && cell != 'E')
		return ;
	if (game->map.y == 0 || game->map.y == game->map.height - 1
		|| game->map.x == 0 || game->map.x == game->map.width - 1)
		printerror_cleanup(game, "Map must be completely surrounded by walls!");
	else if (game->map.grid[game->map.y - 1][game->map.x] == ' '
		|| game->map.grid[game->map.y + 1][game->map.x] == ' '
		|| game->map.grid[game->map.y][game->map.x - 1] == ' '
		|| game->map.grid[game->map.y][game->map.x + 1] == ' ')
		printerror_cleanup(game, "Map mustn't have any internal openings ");
}

int	validate_map(t_game *game)
{
	int	player_count;

	player_count = 0;
	game->map.y = 0;
	while (game->map.y < game->map.height)
	{
		game->map.x = 0;
		while (game->map.x < game->map.width)
		{
			check_map_element(game,
				game->map.grid[game->map.y][game->map.x], &player_count);
			wall_check(game,
				game->map.grid[game->map.y][game->map.x]);
			game->map.x++;
		}
		game->map.y++;
	}
	if (player_count < 1)
		printerror_cleanup(game,
			"Map must contain exactly one player position!");
	return (SUCCESS);
}
