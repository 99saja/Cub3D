/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_free.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/21 14:03:52 by sal-bost          #+#    #+#             */
/*   Updated: 2025/12/21 14:04:19 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	valid_fd(int fd, char **line_stock)
{
	if (fd < 0 || BUFFER_SIZE <= 0)
	{
		free(*line_stock);
		*line_stock = NULL;
		return (0);
	}
	return (1);
}
