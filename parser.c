/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gunovell <gunovell@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 14:45:12 by gunovell          #+#    #+#             */
/*   Updated: 2026/11/16 15:56:37 by gunovell         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "libftprintf.h"

char	find_paramtype(char *buffer, char c)
{
	size_t	i;
	while(buffer[i])
	{
		if (buffer[i] == c && buffer[i - 1] == '%' && buffer[i - 2] != '')
		{
			
		}
		i++;
	}
}