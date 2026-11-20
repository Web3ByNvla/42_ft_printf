/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gunovell <gunovell@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 10:16:26 by gunovell          #+#    #+#             */
/*   Updated: 2026/11/20 16:28:59 by gunovell         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdio.h>
#include <stdarg.h>

size_t	ft_strlen(char *str)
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
		return (-1);
	}
	size = write(fd, str, ft_strlen(str));
	return (size);
}

int	ft_putchar_fd(char c, int fd)
{
	int		size;
	return(size = write(fd, &c, 1));

}

int check_percent(char format)
{
	if(format == '%')
		return (1);
	return(0);
}

int	ft_putnbr_base(unsigned long nbr, char specifier, int fd)
{
	char	*base;
	int		size;
	int		res;

	res = 0;
	if (specifier == 'x')
		base = "0123456789abcdef";
	else
		base = "0123456789ABCDEF";
	size = 2;
	if(nbr >= 15)
	{
		res = ft_putnbr_base(nbr / 16, specifier, fd);
		if(res == - 1)
			return (-1);
		size += res;
	}
	if(ft_putchar_fd(base[nbr % 16], fd) == -1)
		return(-1);
	return(size + 1);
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

int get_specifier(char specifier, va_list arg, int fd)
{
	if (specifier == 'c')
		return (ft_putchar_fd((char)va_arg(arg, int), fd));
	else if (specifier == 's')
		return (ft_putstr_fd(va_arg(arg, char *), fd));
	else if (specifier ==  'p')
		return (write(1, "0x", 2), ft_putnbr_base((unsigned long)va_arg(arg, void *), specifier, fd));
	else if (specifier == 'd' || specifier == 'i')
		return (ft_putnbr_fd(va_arg(arg, int), fd));
	else if (specifier == 'u')
		return(ft_putnbr_fd((unsigned int)va_arg(arg, unsigned int), fd));
	else if ((specifier == 'x') || (specifier == 'X'))
		return (ft_putnbr_base(va_arg(arg, int), specifier, fd));
	else if (specifier == '%')
		return(ft_putchar_fd('%', fd));
	return (0);
}

int	ft_printf(char *format, ...)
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
			count_bytes += get_specifier(format[i + 1], arg, 1);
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

int main()
{
	char *buffer;
	char c = 's';
	ft_printf("hello c'e%ct moi\n", 'H');
	ft_printf("%s c'est moi\n", " Hello");
	ft_printf("hello mon adress est : %p\n", buffer);
	ft_printf("la valeur de %d en hexa est :%x\n", 123456, 123456);
	write (1, "\n", 1);
	printf("hello c'e%ct moi\n", 'H');
	printf("%s c'est moi\n", " Hello");
	printf("hello mon adress est : %p\n", buffer);
	printf("la valeur de %d en hexa est :%x\n", 123456, 123456);
	return(0);
}


