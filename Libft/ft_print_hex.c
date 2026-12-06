/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_hex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sajabosta <sajabosta@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 16:12:25 by sal-bost          #+#    #+#             */
/*   Updated: 2025/12/02 16:11:57 by sajabosta        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_print_hex(unsigned int n, char format)
{
	char	*hex_chr;
	char	c;
	int		count;

	count = 0;
	if (format == 'x')
		hex_chr = "0123456789abcdef";
	else if (format == 'X')
		hex_chr = "0123456789ABCDEF";
	else
		return (0);
	if (n >= 16)
		count += ft_print_hex(n / 16, format);
	c = hex_chr[n % 16];
	count += write(1, &c, 1);
	return (count);
}
