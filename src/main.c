/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/01 10:08:16 by sal-bost          #+#    #+#             */
/*   Updated: 2026/07/12 11:25:06 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	init_texture(t_game *game)
{
	int	i;

	i = 0;
	while (i < 4)
	{
		game->wall_texture[i].img = NULL;
		i++;
	}
}

static void	init_game(t_game *game)
{
	ft_memset(game, 0, sizeof(t_game));
	game->map.grid = NULL;
	game->map.texture_path[0] = NULL;
	game->map.texture_path[1] = NULL;
	game->map.texture_path[2] = NULL;
	game->map.texture_path[3] = NULL;
	game->map.ceiling = -1;
	game->map.floor = -1;
	init_texture(game);
}

static void	check_args(int ac, char **av)
{
	int	len;

	if (ac != 2)
		print_error("Usage: ./cub3D <map.cub>");
	len = ft_strlen(av[1]);
	if (len < 4 || ft_strncmp(av[1] + len - 4, ".cub", 4) != 0)
		print_error("Map file must have a .cub extension");
	if (len >= 5 && (av[1][len - 5] == '/' || av[1][len - 5] == ' '))
		print_error("Invalid map filename[filename.cub]");
}

int	main(int ac, char **av)
{
	t_game	game;

	check_args(ac, av);
	init_game(&game);
	if (parse(&game, av[1]) != SUCCESS)
		printerror_cleanup(&game, "Parsing failed!");
	launch_game(&game);
	return (0);
}
