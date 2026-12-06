/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps_main.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/13 11:02:45 by sal-bost          #+#    #+#             */
/*   Updated: 2026/07/13 11:02:46 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static char	*add_map(t_game *game, char *final_map, char *line)
{
	char	*copy;

	copy = ft_strjoin(final_map, line);
	free(final_map);
	if (!copy)
	{
		free(line);
		get_next_line(-1);
		printerror_cleanup(game, "Memory allocation failed");
	}
	return (copy);
}

static char	**read_all_lines(t_game *game, int fd)
{
	char	*final_map;
	char	**map_array;
	char	*line;

	final_map = ft_strdup("");
	if (!final_map)
		printerror_cleanup(game, "Memory allocation failed");
	line = get_next_line(fd);
	while (line)
	{
		final_map = add_map(game, final_map, line);
		free(line);
		line = get_next_line(fd);
	}
	line = get_next_line(-1);
	map_array = split_map_lines(game, final_map);
	free(final_map);
	if (!map_array)
		printerror_cleanup(game, "Memory allocation failed");
	return (map_array);
}

int	parse(t_game *game, char *file_path)
{
	int		fd;

	fd = open(file_path, O_RDONLY);
	if (fd == -1)
		print_error("Cannot open file || No such file or directory");
	game->lines = read_all_lines(game, fd);
	close(fd);
	parse_map(game, game->lines);
	map_free(game->lines);
	game->lines = NULL;
	validate_map(game);
	return (SUCCESS);
}
