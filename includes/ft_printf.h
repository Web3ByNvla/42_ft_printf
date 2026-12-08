/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gunovell <gunovell@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 08:31:53 by gunovell          #+#    #+#             */
/*   Updated: 2026/12/08 09:21:56 by gunovell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>

int	ft_putstr_fd(char *str, int fd);
int	ft_printf(const char *format, ...);
int	ft_putchar_fd(char c, int fd);
int	ft_putnbr_base(unsigned long nbr, char specifier, int fd);
int	ft_u_putnbr_fd(unsigned int nbr, int fd);
int	ft_putnbr_fd(int nbr, int fd);
int	pointer(va_list *arg, int fd, char specifier);
#endif
