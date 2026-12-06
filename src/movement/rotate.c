/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/23 15:11:49 by sal-bost          #+#    #+#             */
/*   Updated: 2026/06/23 15:15:08 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	rotate_left(t_game *game, double rot)
{
	double	old_dir_x;
	double	old_plane_x;

	old_dir_x = game->barbie_h.dir_x;
	game->barbie_h.dir_x = game->barbie_h.dir_x * cos(-rot)
		- game->barbie_h.dir_y * sin(-rot);
	game->barbie_h.dir_y = old_dir_x * sin(-rot)
		+ game->barbie_h.dir_y * cos(-rot);
	old_plane_x = game->barbie_h.c_x;
	game->barbie_h.c_x = game->barbie_h.c_x * cos(-rot)
		- game->barbie_h.c_y * sin(-rot);
	game->barbie_h.c_y = old_plane_x * sin(-rot)
		+ game->barbie_h.c_y * cos(-rot);
}

void	rotate_right(t_game *game, double rot)
{
	double	old_dir_x;
	double	old_plane_x;

	old_dir_x = game->barbie_h.dir_x;
	game->barbie_h.dir_x = game->barbie_h.dir_x * cos(rot)
		- game->barbie_h.dir_y * sin(rot);
	game->barbie_h.dir_y = old_dir_x * sin(rot)
		+ game->barbie_h.dir_y * cos(rot);
	old_plane_x = game->barbie_h.c_x;
	game->barbie_h.c_x = game->barbie_h.c_x * cos(rot)
		- game->barbie_h.c_y * sin(rot);
	game->barbie_h.c_y = old_plane_x * sin(rot)
		+ game->barbie_h.c_y * cos(rot);
}
