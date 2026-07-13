/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pauhenr2 <pauhenr2@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/01 11:39:35 by pauhenr2          #+#    #+#             */
/*   Updated: 2026/07/12 23:21:28 by pauhenr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*update_buf(char *buf)
{
	char	*new_buf;
	size_t	i;
	size_t	j;

	i = 0;
	while (buf[i] && buf[i] != '\n')
		i++;
	if (buf[i] == '\0')
	{
		free(buf);
		return (NULL);
	}
	i++;
	new_buf = ft_calloc(ft_strlen(buf + i) + 1, 1);
	if (!new_buf)
	{
		free(buf);
		return (NULL);
	}
	j = 0;
	while (buf[i])
		new_buf[j++] = buf[i++];
	free(buf);
	return (new_buf);
}

static char	*find_line(char *buf)
{
	char	*line;
	size_t	i;

	i = 0;
	if (buf[0] == '\0')
	{
		free(buf);
		return (NULL);
	}
	while (buf[i] && buf[i] != '\n')
		i++;
	if (buf[i] == '\n')
		i++;
	line = ft_substr(buf, 0, i);
	return (line);
}

static char	*read_file_line(int fd, char *buf)
{
	ssize_t	nbytes_read;
	char	*temp_buf;

	temp_buf = ft_calloc(BUFFER_SIZE + 1, sizeof(char));
	if (!temp_buf)
		return (NULL);
	nbytes_read = 1;
	while (nbytes_read > 0 && !ft_strchr(buf, '\n'))
	{
		nbytes_read = read(fd, temp_buf, BUFFER_SIZE);
		if (nbytes_read < 0)
		{
			free(temp_buf);
			free(buf);
			return (NULL);
		}
		temp_buf[nbytes_read] = '\0';
		buf = unite_release_buffers(buf, temp_buf);
	}
	free(temp_buf);
	return (buf);
}

char	*get_next_line(int fd)
{
	static char	*buf;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (!buf)
		buf = ft_calloc(1, 1);
	if (!buf)
		return (NULL);
	buf = read_file_line(fd, buf);
	if (!buf)
		return (NULL);
	line = find_line(buf);
	if (!line)
	{
		buf = NULL;
		return (NULL);
	}
	buf = update_buf(buf);
	return (line);
}
