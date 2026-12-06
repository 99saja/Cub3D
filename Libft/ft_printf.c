/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sajabosta <sajabosta@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 13:26:19 by sal-bost          #+#    #+#             */
/*   Updated: 2025/12/02 16:12:16 by sajabosta        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_specifier(char format, va_list ap);

int	ft_printf(const char *format, ...)
{
	va_list	ap;
	int		count;
	int		i;

	i = 0;
	count = 0;
	if (!format)
		return (-1);
	va_start (ap, format);
	while (format[i])
	{
		if (format[i] == '%' && format[i + 1])
		{
			count += ft_specifier(format[i + 1], ap);
			i += 2;
		}
		else
		{
			count += ft_print_char (format[i]);
			i++;
		}
	}
	va_end (ap);
	return (count);
}

static int	ft_specifier(char format, va_list ap)
{
	if (format == 'c')
		return (ft_print_char(va_arg(ap, int)));
	else if (format == 's')
		return (ft_print_str(va_arg(ap, char *)));
	else if (format == 'd' || format == 'i')
		return (ft_print_digit(va_arg(ap, int)));
	else if (format == 'u')
		return (ft_print_unsigned_int(va_arg(ap, unsigned int)));
	else if (format == 'X' || format == 'x')
		return (ft_print_hex(va_arg(ap, unsigned int), format));
	else if (format == 'p')
		return (ft_print_ptr(va_arg(ap, void *)));
	else if (format == '%')
		return (ft_print_char('%'));
	return (0);
}
