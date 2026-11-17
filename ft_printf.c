/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gunovell <gunovell@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 14:13:59 by gunovell          #+#    #+#             */
/*   Updated: 2026/11/17 16:44:06 by gunovell         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "libftprintf.h"
#include "libft.h"


int ft_printf(const char *format)
{
	char		find;
	t_type_list	lst = {"dcspiuxX"};
	if (!format)
	{
		ft_putstr_fd("Je sort la", 1);
		return(0);
	}
	find = find_paramtype(format, lst);
	if (find == '\0')
	{
		return(ft_putstr_fd((char *)format, 1), ft_strlen(format));
		ft_putstr_fd("Je sort ici", 1);
	}
	ft_putchar_fd(find, 1);
	return(1);
}


int	main(int argc, char **argv)
{
	if (argc != 2)
		return (1);
	int result = ft_printf(argv[1]);
	if (result == 0)
		return(1);
	return (0);
}