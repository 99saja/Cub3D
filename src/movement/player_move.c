/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_move.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/23 15:11:47 by sal-bost          #+#    #+#             */
/*   Updated: 2026/06/23 15:11:48 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	key_press(int keycode, t_game *game)
{
	if (keycode == KEY_W)
		game->keys.w = 1;
	if (keycode == KEY_S)
		game->keys.s = 1;
	if (keycode == KEY_A)
		game->keys.a = 1;
	if (keycode == KEY_D)
		game->keys.d = 1;
	if (keycode == KEY_LEFT)
		game->keys.left = 1;
	if (keycode == KEY_RIGHT)
		game->keys.right = 1;
	if (keycode == KEY_ESC)
		game_exit_cleanup(game, SUCCESS);
	return (0);
}

int	key_release(int keycode, t_game *game)
{
	if (keycode == KEY_W)
		game->keys.w = 0;
	if (keycode == KEY_S)
		game->keys.s = 0;
	if (keycode == KEY_A)
		game->keys.a = 0;
	if (keycode == KEY_D)
		game->keys.d = 0;
	if (keycode == KEY_LEFT)
		game->keys.left = 0;
	if (keycode == KEY_RIGHT)
		game->keys.right = 0;
	return (0);
}

int	is_wall(t_game *game, double x, double y)
{
	if (game->map.grid[(int)y][(int)x] == '1')
		return (1);
	return (0);
}

void	move_player(t_game *game)
{
	double	move;
	double	rot;

	move = MOVE_SPEED;
	rot = ROT_SPEED;
	if (game->keys.w)
		move_w(game, move);
	if (game->keys.s)
		move_s(game, move);
	if (game->keys.a)
		move_a(game, move);
	if (game->keys.d)
		move_d(game, move);
	if (game->keys.left)
		rotate_left(game, rot);
	if (game->keys.right)
		rotate_right(game, rot);
}
