/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   errors.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/13 11:02:26 by sal-bost          #+#    #+#             */
/*   Updated: 2026/07/13 11:02:27 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	printerror_cleanup(t_game *game, char *msg)
{
	ft_putstr_fd(PINK_BOLD, 2);
	ft_putstr_fd("Error\n", 2);
	ft_putstr_fd(PINK_BOLD, 2);
	ft_putstr_fd(msg, 2);
	ft_putstr_fd("\n", 2);
	ft_putstr_fd(RESET, 2);
	if (game)
		game_exit_cleanup(game, FAILED);
	exit(FAILED);
}

void	print_error(char *message)
{
	ft_putstr_fd(PINK_BOLD, 2);
	ft_putstr_fd("Error\n", 2);
	ft_putstr_fd(PINK_BOLD, 2);
	ft_putstr_fd(message, 2);
	ft_putstr_fd("\n", 2);
	ft_putstr_fd(RESET, 2);
	exit(FAILED);
}
