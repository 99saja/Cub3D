/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_ptr.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sajabosta <sajabosta@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 17:07:48 by sal-bost          #+#    #+#             */
/*   Updated: 2025/12/02 16:12:00 by sajabosta        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_print_hexptr(unsigned long n)
{
	char	*hex_chr;
	char	c;
	int		count;

	count = 0;
	hex_chr = "0123456789abcdef";
	if (n >= 16)
		count += ft_print_hexptr(n / 16);
	c = hex_chr[n % 16];
	count += write(1, &c, 1);
	return (count);
}

int	ft_print_ptr(void *ptr)
{
	unsigned long	p;
	int				count;

	if (ptr == NULL)
		return (write (1, "(nil)", 5));
	p = (unsigned long)ptr;
	count = write(1, "0x", 2);
	count += ft_print_hexptr(p);
	return (count);
}
