/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps_color_texture.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/01 10:05:41 by sal-bost          #+#    #+#             */
/*   Updated: 2026/07/01 10:05:41 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	parse_texture(t_game *game, char *line, int type)
{
	int		i;
	char	*exact_path;

	i = 2;
	while (line[i] && (line[i] == ' ' || (line[i] >= 9 && line[i] <= 13)))
		i++;
	if (game->map.texture_path[type] != NULL)
		printerror_cleanup(game, "Duplicate texture identifier found!");
	exact_path = ft_strtrim(line + i, " \t\n\v\f\r");
	if (!exact_path || *exact_path == '\0')
	{
		if (exact_path)
			free(exact_path);
		printerror_cleanup(game, "Texture path is empty!");
	}
	validate_texture_file(game, exact_path);
	game->map.texture_path[type] = exact_path;
}

static	int	is_all_digit(char *line)
{
	char	*trimmed;
	int		i;

	i = 0;
	trimmed = ft_strtrim(line, " \t\n\f\v\r");
	if (!trimmed || *trimmed == '\0' || ft_strlen(trimmed) > 3)
	{
		if (trimmed)
			free(trimmed);
		return (FAILED);
	}
	while (trimmed[i])
	{
		if (!ft_isdigit(trimmed[i]))
		{
			free(trimmed);
			return (FAILED);
		}
		i++;
	}
	free(trimmed);
	return (SUCCESS);
}

static int	skip_spaces_identifier(char *line)
{
	int	i;

	i = 0;
	while (line[i] && (line[i] == ' ' || (line[i] >= 9 && line[i] <= 13)))
		i++;
	if (line[i] == 'F' || line[i] == 'C')
		i++;
	while (line[i] && (line[i] == ' ' || (line[i] >= 9 && line[i] <= 13)))
		i++;
	return (i);
}

static void	validate_and_convert(t_game *game, char **splited, int *rgb_color)
{
	int	count;

	count = 0;
	while (splited[count])
		count++;
	if (count != 3)
	{
		map_free(splited);
		printerror_cleanup(game, "Invalid (F) &  Ceiling (C) RGB format!");
	}
	count = -1;
	while (++count < 3)
	{
		if (is_all_digit(splited[count]) == FAILED)
		{
			map_free(splited);
			printerror_cleanup(game, "RGB must contain only digits!");
		}
		rgb_color[count] = ft_atoi(splited[count]);
		if (rgb_color[count] < 0 || rgb_color[count] > 255)
		{
			map_free(splited);
			printerror_cleanup(game, "RGB values must be 0-255!");
		}
	}
}

void	parse_color(t_game *game, char *line, int type)
{
	int		start;
	char	**splited;
	int		rgb_color[3];

	start = skip_spaces_identifier(line);
	if ((type == C && game->map.ceiling != -1)
		|| (type == F && game->map.floor != -1))
		printerror_cleanup(game, "Color configuration is duplicated!");
	if (count_commas(line + start) != 2)
		printerror_cleanup(game, "Invalid RGB comma formatting!");
	splited = ft_split(line + start, ',');
	if (!splited)
		printerror_cleanup(game, "Memory allocation failed for RGB!");
	validate_and_convert(game, splited, rgb_color);
	if (type == C)
		game->map.ceiling = (rgb_color[0] << 16)
			| (rgb_color[1] << 8) | rgb_color[2];
	else if (type == F)
		game->map.floor = (rgb_color[0] << 16)
			| (rgb_color[1] << 8) | rgb_color[2];
	map_free(splited);
}
