/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps_map.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/01 10:07:02 by sal-bost          #+#    #+#             */
/*   Updated: 2026/07/01 11:49:01 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	find_height(t_game *game, char **map_lines)
{
	int		i;
	int		j;
	char	*trimmed;

	i = -1;
	while (map_lines[++i])
	{
		trimmed = skip_whitespace(map_lines[i]);
		if (*trimmed == '\0' || *trimmed == '\n')
		{
			j = i;
			while (map_lines[j])
			{
				trimmed = skip_whitespace(map_lines[j]);
				if (*trimmed != '\0' && *trimmed != '\n')
					printerror_cleanup(game, "Empty line inside the map!");
				j++;
			}
			break ;
		}
		check_map_line_chars(game, map_lines[i]);
	}
	if (i == 0)
		printerror_cleanup(game, "Empty or invalid map!");
	game->map.height = i;
}

static void	find_width(t_game *game, char **map_lines)
{
	int	j;
	int	len;

	j = 0;
	game->map.width = 0;
	while (j < game->map.height)
	{
		len = ft_strlen(map_lines[j]);
		if (len > 0 && map_lines[j][len - 1] == '\n')
			len--;
		if (len > game->map.width)
			game->map.width = len;
		j++;
	}
}

static char	*normalize_line(t_game *game, char *orig_lines)
{
	char	*new_line;
	int		orig_len;
	int		i;

	new_line = malloc(sizeof(char) * (game->map.width + 1));
	if (!new_line)
		printerror_cleanup(game, "Memory allocation failed!");
	orig_len = ft_strlen(orig_lines);
	if (orig_len > 0 && orig_lines[orig_len - 1] == '\n')
		orig_len--;
	i = 0;
	while (i < game->map.width)
	{
		if (i < orig_len)
			new_line[i] = orig_lines[i];
		else
			new_line[i] = ' ';
		i++;
	}
	new_line[i] = '\0';
	return (new_line);
}

static void	fill_grid(t_game *game, char **map_lines)
{
	int	j;

	j = 0;
	while (j < game->map.height)
	{
		game->map.grid[j] = normalize_line(game, map_lines[j]);
		j++;
	}
	game->map.grid[j] = NULL;
}

void	map_collection(t_game *game, char **map_lines)
{
	if (!map_lines || !*map_lines)
		printerror_cleanup(game, "Empty or invalid map!");
	find_height(game, map_lines);
	game->map.grid = malloc(sizeof(char *) * (game->map.height + 1));
	if (!game->map.grid)
		printerror_cleanup(game, "Memory allocation failed!");
	ft_memset(game->map.grid, 0, sizeof(char *) * (game->map.height + 1));
	find_width(game, map_lines);
	fill_grid(game, map_lines);
}
