/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps_identifier.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/01 10:20:15 by sal-bost          #+#    #+#             */
/*   Updated: 2026/07/01 10:20:16 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	check_elements(t_game *game, char *trimmed)
{
	if (ft_strncmp(trimmed, "NO", 2) == 0
		&& (trimmed[2] == ' ' || trimmed[2] == '\t' || trimmed[2] == '\0'))
		parse_texture(game, trimmed, NO);
	else if (ft_strncmp(trimmed, "SO", 2) == 0
		&& (trimmed[2] == ' ' || trimmed[2] == '\t' || trimmed[2] == '\0'))
		parse_texture(game, trimmed, SO);
	else if (ft_strncmp(trimmed, "WE", 2) == 0
		&& (trimmed[2] == ' ' || trimmed[2] == '\t' || trimmed[2] == '\0'))
		parse_texture(game, trimmed, WE);
	else if (ft_strncmp(trimmed, "EA", 2) == 0
		&& (trimmed[2] == ' ' || trimmed[2] == '\t' || trimmed[2] == '\0'))
		parse_texture(game, trimmed, EA);
	else if (trimmed[0] == 'F'
		&& (trimmed[1] == ' ' || trimmed[1] == '\t' || trimmed[1] == '\0'))
		parse_color(game, trimmed, F);
	else if (trimmed[0] == 'C'
		&& (trimmed[1] == ' ' || trimmed[1] == '\t' || trimmed[1] == '\0'))
		parse_color(game, trimmed, C);
	else
		return (FAILED);
	return (SUCCESS);
}

static void	check_map_start(t_game *game, int elements_count,
		int *is_map_started, char **line_ptr)
{
	if (elements_count < 6)
	{
		if (game->map.texture_path[NO] == NULL
			&& game->map.texture_path[SO] == NULL
			&& game->map.texture_path[WE] == NULL
			&& game->map.texture_path[EA] == NULL
			&& game->map.floor == -1 && game->map.ceiling == -1)
			printerror_cleanup(game,
				"Map file is empty || missing all textures/colors!");
		printerror_cleanup(game,
			"Invalid elements count!"
			"All 4 textures 🌌 & 2 colors 🎨 must be defined before the map🗺️");
	}
	if (*is_map_started == 0)
	{
		map_collection(game, line_ptr);
		*is_map_started = 1;
	}
}

static void	handle_map_line(t_game *game, int elements_count,
		int *is_map_started, char **lines_i)
{
	char	*trimmed;

	trimmed = skip_whitespace(*lines_i);
	if (*trimmed == '1' || *trimmed == '0' || *trimmed == 'N'
		|| *trimmed == 'S' || *trimmed == 'E' || *trimmed == 'W')
		check_map_start(game, elements_count, is_map_started, lines_i);
	else
		printerror_cleanup(game, "Invalid line or element in file!");
}

static int	process_line(t_game *game, char **lines,
		int *elements_count, int *is_map_started)
{
	char	*trimmed;

	trimmed = skip_whitespace(*lines);
	if (*trimmed == '\0' || *trimmed == '\n')
	{
		if (*is_map_started != 0)
			return (SUCCESS);
		return (FAILED);
	}
	if (*is_map_started == 0 && check_elements(game, trimmed) == SUCCESS)
		(*elements_count)++;
	else
	{
		handle_map_line(game, *elements_count, is_map_started, lines);
		if (*is_map_started != 0)
			return (SUCCESS);
	}
	return (FAILED);
}

void	parse_map(t_game *game, char **lines)
{
	int	i;
	int	elements_count;
	int	is_map_started;

	i = -1;
	elements_count = 0;
	is_map_started = 0;
	while (lines[++i])
	{
		if (process_line(game, &lines[i],
				&elements_count, &is_map_started) == SUCCESS)
			break ;
	}
	if (elements_count < 6 || !game->map.grid)
		printerror_cleanup(game, "Critical missing elements in file!");
}
