
#include <unistd.h>
#include <stdio.h>

int	ft_putchar_fd(char c, int fd)
{
	return(write(fd, &c, 1));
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
int	main()
{
	int size;
	size = ft_putnbr_base(158, 'x', 1);
	write(1, "\n", 1);
	ft_putnbr_fd(158, 1);
}