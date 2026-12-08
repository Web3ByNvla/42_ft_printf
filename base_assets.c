/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   base_assets.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gunovell <gunovell@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 15:06:59 by gunovell          #+#    #+#             */
/*   Updated: 2026/12/08 09:26:55 by gunovell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"
#include <unistd.h>
#include <stdarg.h>

int	ft_putnbr_base(unsigned long nbr, char specifier, int fd)
{
	char		*base;
	long long	size;
	long long	res;

	res = 0;
	size = 0;
	if (specifier == 'x' || specifier == 'p')
		base = "0123456789abcdef";
	else
		base = "0123456789ABCDEF";
	if (nbr > 15)
	{
		res = ft_putnbr_base(nbr / 16, specifier, fd);
		if (res == -1)
			return (-1);
		size += res;
	}
	if (ft_putchar_fd(base[nbr % 16], fd) == -1)
		return (-1);
	return (size + 1);
}

int	pointer(va_list *arg, int fd, char specifier)
{
	int		bytes;
	void	*p;

	p = (va_arg(*arg, void *));
	if (p == NULL)
		return (write(1, "(nil)", 5));
	bytes = (write(fd, "0x", 2))
		+(ft_putnbr_base((unsigned long)p, specifier, fd));
	if (bytes == -1)
		return (-1);
	return (bytes);
}
