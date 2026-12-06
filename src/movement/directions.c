/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   directions.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/23 15:11:42 by sal-bost          #+#    #+#             */
/*   Updated: 2026/06/23 15:19:13 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	move_w(t_game *game, double move)
{
	if (!is_wall(game, game->barbie_h.pos_x + game->barbie_h.dir_x * move,
			game->barbie_h.pos_y))
		game->barbie_h.pos_x += game->barbie_h.dir_x * move;
	if (!is_wall(game, game->barbie_h.pos_x, game->barbie_h.pos_y
			+ game->barbie_h.dir_y * move))
		game->barbie_h.pos_y += game->barbie_h.dir_y * move;
}

void	move_s(t_game *game, double move)
{
	if (!is_wall(game, game->barbie_h.pos_x - game->barbie_h.dir_x * move,
			game->barbie_h.pos_y))
		game->barbie_h.pos_x -= game->barbie_h.dir_x * move;
	if (!is_wall(game, game->barbie_h.pos_x, game->barbie_h.pos_y
			- game->barbie_h.dir_y * move))
		game->barbie_h.pos_y -= game->barbie_h.dir_y * move;
}

void	move_a(t_game *game, double move)
{
	if (!is_wall(game, game->barbie_h.pos_x - game->barbie_h.c_x * move,
			game->barbie_h.pos_y))
		game->barbie_h.pos_x -= game->barbie_h.c_x * move;
	if (!is_wall(game, game->barbie_h.pos_x, game->barbie_h.pos_y
			- game->barbie_h.c_y * move))
		game->barbie_h.pos_y -= game->barbie_h.c_y * move;
}

void	move_d(t_game *game, double move)
{
	if (!is_wall(game, game->barbie_h.pos_x + game->barbie_h.c_x * move,
			game->barbie_h.pos_y))
		game->barbie_h.pos_x += game->barbie_h.c_x * move;
	if (!is_wall(game, game->barbie_h.pos_x, game->barbie_h.pos_y
			+ game->barbie_h.c_y * move))
		game->barbie_h.pos_y += game->barbie_h.c_y * move;
}
