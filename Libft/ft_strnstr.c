/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 09:25:31 by sal-bost          #+#    #+#             */
/*   Updated: 2025/08/29 09:25:33 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strnstr(const char *big, const char *little, size_t len)
{
	size_t	h;
	size_t	n;

	if (!*little)
		return ((char *)big);
	h = 0;
	while (big[h] && h < len)
	{
		n = 0;
		while (big[h + n] == little[n] && (h + n) < len)
		{
			n++;
			if (!little[n])
				return ((char *)big + h);
		}
		h++;
	}
	return (NULL);
}
