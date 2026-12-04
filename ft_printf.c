/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gunovell <gunovell@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 10:16:26 by gunovell          #+#    #+#             */
/*   Updated: 2026/12/04 15:15:38 by gunovell         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */


#include <stdarg.h>
#include "ft_printf.h"
#include <unistd.h>

static int check_percent(char format)
{
	if (format == '%')
		return (1);
	return (0);
}

static int get_specifier(char specifier, va_list *arg, int fd)
{
	if (specifier == 'c')
		return (ft_putchar_fd((char)va_arg(*arg, int), fd));
	else if (specifier == 's')
		return (ft_putstr_fd(va_arg(*arg, char *), fd));
	else if (specifier ==  'p')
		return (write(1, "0x", 2) +
		ft_putnbr_base((unsigned long)va_arg(*arg, int), specifier, fd));
	else if (specifier == 'd' || specifier == 'i')
		return (ft_putnbr_fd(va_arg(*arg, int), fd));
	else if (specifier == 'u')
		return (ft_u_putnbr_fd(va_arg(*arg, unsigned int), fd));
	else if ((specifier == 'x') || (specifier == 'X'))
		return (ft_putnbr_base(va_arg(*arg, unsigned int), specifier, fd));
	else if (specifier == '%')
		return (ft_putchar_fd('%', fd));
	else if (!arg)
		return (ft_putstr_fd("(nil)", fd));
	return (-1);
}

int	ft_printf(const char *format, ...)
{
	va_list		arg;
	va_start	(arg, format);
	int			i;
	int			count_bytes;

	if (!format)
		return (-1);
	count_bytes = 0;
	i = 0;
	while(format[i])
	{
		if (check_percent(format[i]) && format[i + 1])
		{
			count_bytes += get_specifier(format[i + 1], &arg, 1);
			if (count_bytes == -1)
				return (-1);
			i++;
		}
		else
		{
			ft_putchar_fd(format[i], 1);
			count_bytes++;
		}
		i++;
	}
	va_end(arg);
	return (count_bytes);
}
