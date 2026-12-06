/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps_utils.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/01 10:07:10 by sal-bost          #+#    #+#             */
/*   Updated: 2026/07/01 10:07:11 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	set_vertical_dir(t_game *game, char cell)
{
	if (cell == 'N')
	{
		game->barbie_h.dir_x = 0.0;
		game->barbie_h.dir_y = -1.0;
		game->barbie_h.c_x = 0.66;
		game->barbie_h.c_y = 0.0;
	}
	else if (cell == 'S')
	{
		game->barbie_h.dir_x = 0.0;
		game->barbie_h.dir_y = 1.0;
		game->barbie_h.c_x = -0.66;
		game->barbie_h.c_y = 0.0;
	}
}

static void	set_horizontal_dir(t_game *game, char cell)
{
	if (cell == 'E')
	{
		game->barbie_h.dir_x = 1.0;
		game->barbie_h.dir_y = 0.0;
		game->barbie_h.c_x = 0.0;
		game->barbie_h.c_y = 0.66;
	}
	else if (cell == 'W')
	{
		game->barbie_h.dir_x = -1.0;
		game->barbie_h.dir_y = 0.0;
		game->barbie_h.c_x = 0.0;
		game->barbie_h.c_y = -0.66;
	}
}

void	set_player_direction(t_game *game, char cell)
{
	if (cell == 'N' || cell == 'S')
		set_vertical_dir(game, cell);
	else if (cell == 'E' || cell == 'W')
		set_horizontal_dir(game, cell);
}

int	count_commas(char *str)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (str[i])
	{
		if (str[i] == ',')
			count++;
		i++;
	}
	return (count);
}
