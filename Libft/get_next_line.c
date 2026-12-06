/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/21 13:34:35 by sal-bost          #+#    #+#             */
/*   Updated: 2025/12/21 14:05:46 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static char	*harvest_line(char *line_stock)
{
	char	*new_line;
	char	*line;
	size_t	len;

	if (!line_stock)
		return (NULL);
	new_line = ft_strchr_gnl(line_stock, '\n');
	if (!new_line)
		len = ft_strlen_gnl(line_stock);
	else
		len = new_line - line_stock + 1;
	line = ft_substr_gnl(line_stock, 0, len);
	if (!line || *line == '\0')
	{
		free(line);
		return (NULL);
	}
	return (line);
}

static char	*keep_rest(char *line_stock)
{
	char	*new_line;
	char	*new_line_stock;

	if (!line_stock)
		return (NULL);
	new_line = ft_strchr_gnl (line_stock, '\n');
	if (!new_line)
	{
		free (line_stock);
		return (NULL);
	}
	if (*(new_line + 1) == '\0')
	{
		free(line_stock);
		return (NULL);
	}
	new_line_stock = ft_substr_gnl(new_line + 1, 0, ft_strlen(new_line + 1));
	if (!new_line_stock)
	{
		free (line_stock);
		return (NULL);
	}
	free (line_stock);
	return (new_line_stock);
}

static char	*read_and_join(int fd, char *line_stock, char *buffer)
{
	ssize_t	count;
	char	*saved;

	count = 1;
	while (!ft_strchr_gnl(line_stock, '\n') && count > 0)
	{
		count = read(fd, buffer, BUFFER_SIZE);
		if (count < 0)
		{
			free(line_stock);
			return (NULL);
		}
		buffer[count] = '\0';
		saved = ft_strjoin_gnl(line_stock, buffer);
		if (!saved)
		{
			free(line_stock);
			return (NULL);
		}
		free (line_stock);
		line_stock = saved;
	}
	return (line_stock);
}

static char	*refill_line_stock(int fd, char *line_stock)
{
	char	*buffer;

	if (!line_stock)
		line_stock = ft_strdup_gnl("");
	buffer = (char *)malloc((BUFFER_SIZE + 1) * sizeof(char));
	if (!buffer)
	{
		free (line_stock);
		return (NULL);
	}
	line_stock = read_and_join(fd, line_stock, buffer);
	free (buffer);
	return (line_stock);
}

char	*get_next_line(int fd)
{
	static char	*line_stock;
	char		*line;

	if (!valid_fd(fd, &line_stock))
		return (NULL);
	line_stock = refill_line_stock(fd, line_stock);
	if (!line_stock || *line_stock == '\0')
	{
		free(line_stock);
		line_stock = NULL;
		return (NULL);
	}
	line = harvest_line(line_stock);
	if (!line)
	{
		free(line_stock);
		line_stock = NULL;
		return (NULL);
	}
	line_stock = keep_rest(line_stock);
	return (line);
}
