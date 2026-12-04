/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   util.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gunovell <gunovell@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 15:06:59 by gunovell          #+#    #+#             */
/*   Updated: 2026/12/04 15:16:53 by gunovell         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"
#include <unistd.h>
#include <stdarg.h>

static size_t	ft_strlen(char *str)
{
	int	i;

	i = 0;
	if(!str)
		return(0);
	while (str[i])
		i++;
	return (i);
}

int	ft_putstr_fd(char *str, int fd)
{
	int	size;

	size = 0;
	if (!str)
	{
		write(fd, "(null)", 6);
		return (6);
	}
	size = write(fd, str, ft_strlen(str));
	return (size);
}

int	ft_putchar_fd(char c, int fd)
{
	int		size;
	return (size = write(fd, &c, 1));

}

int	ft_putnbr_base(unsigned long nbr, char specifier, int fd)
{
	char			*base;
	long long 		size;
	long long		res;

	res = 0;
	size = 0;
	if (specifier == 'x' || specifier == 'p')
		base = "0123456789abcdef";
	else
		base = "0123456789ABCDEF";
	if (nbr > 15)
	{
		res = ft_putnbr_base(nbr / 16, specifier, fd);
		if (res == - 1)
			return (-1);
		size += res;
	}
	if(ft_putchar_fd(base[nbr % 16], fd) == -1)
		return (-1);
	return (size + 1);
}

int	ft_putnbr_fd(int nbr, int fd)
{
	int		size;
	int		res;
	long	nb;

	nb = nbr;
	res = 0;
	size = 0;
	if(nb < 0)
	{
		if (write(1, "-", 1) == -1)
			return (-1);
		nb = -nb;
		size++;
	}
	if(nb >= 10)
	{
		res = ft_putnbr_fd(nb / 10, fd);
		if (res == -1)
			return (-1);
		size += res;
	}
	if (ft_putchar_fd((nb % 10) + '0', fd) == -1)
		return (-1);
	return(size + 1);
}

int	ft_u_putnbr_fd(unsigned int nbr, int fd)
{
	unsigned int		size;
	int					res;
	unsigned long	nb;

	nb = nbr;
	res = 0;
	size = 0;
	if(nb < 0)
	{
		if (write(1, "-", 1) == -1)
			return (-1);
		nb = -nb;
		size++;
	}
	if(nb >= 10)
	{
		res = ft_putnbr_fd(nb / 10, fd);
		if (res == -1)
			return (-1);
		size += res;
	}

	if (ft_putchar_fd((nb % 10) + '0', fd) == -1)
		return (-1);
	return(size + 1);
}


int pointer(va_list *arg, int fd, char specifier)
{
	int		bytes;
	bytes = (write(fd, "0x", 2)) +
		(ft_putnbr_base((unsigned long)va_arg(*arg, void *), specifier, fd));
	if (bytes == -1)
		return(-1);
	return (bytes);
}
