/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 09:23:24 by sal-bost          #+#    #+#             */
/*   Updated: 2025/08/29 09:23:25 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static	int	ft_digitcount(long int i)
{
	int	count;

	if (i == 0)
		return (1);
	count = 0;
	if (i < 0)
	{
		i = -i;
		count++;
	}
	while (i > 0)
	{
		i /= 10;
		count++;
	}
	return (count);
}

char	*ft_itoa(int n)
{
	int		c;
	long	nb;
	char	*str;

	nb = n;
	c = ft_digitcount(nb);
	str = (char *)malloc((c + 1) * sizeof(char));
	if (!str)
		return (NULL);
	str[c] = '\0';
	if (nb == 0)
		str [0] = '0';
	if (nb < 0)
	{
		str[0] = '-';
		nb = -nb;
	}
	while (nb > 0)
	{
		c--;
		str[c] = (nb % 10) + '0';
		nb /= 10;
	}
	return (str);
}
