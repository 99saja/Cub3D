/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/13 11:02:53 by sal-bost          #+#    #+#             */
/*   Updated: 2026/07/13 11:08:20 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	count_lines(const char *s)
{
	int	count;
	int	i;

	if (!s || !s[0])
		return (0);
	count = 0;
	i = 0;
	while (s[i])
	{
		if (s[i] == '\n')
			count++;
		i++;
	}
	if (s[i - 1] != '\n')
		count++;
	return (count);
}

static char	*extract_line(const char *s, int *i)
{
	int		start;
	char	*line;

	start = *i;
	while (s[*i] && s[*i] != '\n')
		(*i)++;
	line = ft_substr(s, start, *i - start);
	return (line);
}

char	**split_map_lines(t_game *game, char *s)
{
	char	**arr;
	int		n;
	int		i;
	int		j;

	n = count_lines(s);
	arr = malloc(sizeof(char *) * (n + 1));
	if (!arr)
		printerror_cleanup(game, "Memory allocation failed");
	i = 0;
	j = 0;
	while (j < n)
	{
		arr[j] = extract_line(s, &i);
		if (!arr[j])
			printerror_cleanup(game, "Memory allocation failed");
		if (s[i] == '\n')
			i++;
		j++;
	}
	arr[j] = NULL;
	return (arr);
}
