/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   libftprintf.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gunovell <gunovell@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 08:31:29 by gunovell          #+#    #+#             */
/*   Updated: 2026/11/17 16:35:36 by gunovell         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#ifndef LIBFTPRINTF_H
# define LIBFTPRINTF_H

typedef struct s_type_list
{
	const char	*list_type;
}t_type_list;

char	find_paramtype(const char *buffer, t_type_list lst);
int ft_printf(const char *format);

#endif