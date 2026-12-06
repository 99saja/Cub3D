/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps_utils2.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/01 10:07:16 by sal-bost          #+#    #+#             */
/*   Updated: 2026/07/12 11:49:24 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	is_map_char(char c)
{
	return (c == '1' || c == '0' || c == 'N' || c == 'S'
		|| c == 'E' || c == 'W' || c == ' ');
}

void	check_map_line_chars(t_game *game, char *line)
{
	int	i;

	i = 0;
	while (line[i] && line[i] != '\n')
	{
		if (!is_map_char(line[i]))
			printerror_cleanup(game,
				"Unexpected content found after the map block!");
		i++;
	}
}

char	*skip_whitespace(char *line)
{
	while (*line && (*line == ' ' || (*line >= 9 && *line <= 13)))
		line++;
	return (line);
}

void	validate_texture_file(t_game *game, char *exact_path)
{
	int	len;
	int	fd_check;

	len = ft_strlen(exact_path);
	if (len < 4 || ft_strncmp(exact_path + len - 4, ".xpm", 4) != 0)
	{
		free(exact_path);
		printerror_cleanup(game, "Texture file must have a .xpm extension!");
	}
	fd_check = open(exact_path, O_RDONLY);
	if (fd_check == -1)
	{
		free(exact_path);
		printerror_cleanup(game,
			"Texture file does not exist or cannot be opened!");
	}
	close(fd_check);
}
