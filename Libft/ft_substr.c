/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 09:25:45 by sal-bost          #+#    #+#             */
/*   Updated: 2025/08/29 09:25:47 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*e;
	size_t	i;
	size_t	len2;

	i = 0;
	if (!s)
		return (NULL);
	len2 = ft_strlen(s);
	if (len > len2 - start)
		len = len2 - start;
	if (start >= len2)
		return (ft_strdup(""));
	e = (char *)malloc ((len + 1) * sizeof(char));
	if (!e)
		return (NULL);
	while (i < len)
	{
		e[i] = s[start + i];
		i++;
	}
	e[i] = '\0';
	return (e);
}
