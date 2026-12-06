/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 09:24:58 by sal-bost          #+#    #+#             */
/*   Updated: 2025/08/29 09:24:59 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*nstr;
	size_t	total_len;

	if (!s1 || !s2)
		return (NULL);
	total_len = ft_strlen(s1) + ft_strlen(s2);
	nstr = (char *)malloc((total_len + 1) * sizeof(char));
	if (!nstr)
		return (NULL);
	ft_strlcpy (nstr, s1, ft_strlen(s1) + 1);
	ft_strlcat (nstr, s2, total_len +1);
	return (nstr);
}
