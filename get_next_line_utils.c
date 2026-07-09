/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pauhenr2 <pauhenr2@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/09 07:29:29 by pauhenr2          #+#    #+#             */
/*   Updated: 2026/07/09 08:53:16 by pauhenr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*ft_strchr(const char *str, int c)
{
	unsigned char	wanted;

	wanted = (unsigned char)c;
	if (!str)
		return (NULL);
	while (*str)
	{
		if((unsigned char)*str == wanted)
			return ((char *)str);
		str++;
	}
	if ((unsigned char)*str == wanted)
		return ((char *)str);
	return (NULL);
}
