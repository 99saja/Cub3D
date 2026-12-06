/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 09:22:36 by sal-bost          #+#    #+#             */
/*   Updated: 2025/08/29 09:51:42 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_calloc(size_t count, size_t size)
{
	unsigned char	*c;
	size_t			total;

	if (count == 0 || size == 0)
		return (malloc(1));
	total = count * size;
	c = (unsigned char *)malloc(total * sizeof(char));
	if (!c)
		return (NULL);
	ft_bzero (c, total);
	return ((void *)c);
}
