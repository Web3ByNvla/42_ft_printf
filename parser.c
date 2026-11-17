/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gunovell <gunovell@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 14:45:12 by gunovell          #+#    #+#             */
/*   Updated: 2026/11/17 16:46:02 by gunovell         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "libftprintf.h"

static char	check_list(const char *buffer, char c)
{
	char	find;
	size_t 	i;

	i = 0;
	find = '\0';
	while (buffer[i])
	{
		if(c == buffer[i])
		{
			find = buffer[i];
			return (find);
		}
		i++;
	}
	return(find);
}

char	find_paramtype(const char *buffer, t_type_list lst)
{
	size_t	i;
	char	find;

	i = 0;
	find = '\0';
	if (!buffer)
		return ('\0');
	while(buffer[i] != '%' && buffer[i])
		i++;
	if (buffer[i + 1] != '%' && buffer[i + 1])
		find = check_list(lst.list_type, buffer[i + 1]);
	if (find != '\0' && buffer[i] != '\0')
	{
		return (find);
	}
	return('\0');
}
