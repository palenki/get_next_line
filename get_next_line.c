/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pauhenr2 <pauhenr2@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/01 11:39:35 by pauhenr2          #+#    #+#             */
/*   Updated: 2026/07/09 15:24:28 by pauhenr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*find_line(char *buf)
{
	char	*line;
	size_t	i;

	i = 0;
	if (ft_strchr(buf, '\n'))
	{
		while (buf[i] && buf[i] != '\n')
			i++;
		if (buf[i] == '\n')
		{
			i++;
			return (ft_substr(buf, 0, i));
		}
	}
	return (buf);
}

static char	*read_file(int fd, char *buf)
{
	ssize_t	nbytes_read;

	buf = malloc(BUFFER_SIZE + 1);
	if (!buf)
		return (NULL);
	nbytes_read = read(fd, buf, BUFFER_SIZE);
	if (nbytes_read < 0)
		return (NULL);
	buf[nbytes_read] = '\0';
	return (buf);
}

char	*get_next_line(int fd)
{
	static char	*buf;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	buf = read_file(fd, buf);
	if (!buf)
		return (NULL);
	line = find_line(buf);
	return (line);
}
