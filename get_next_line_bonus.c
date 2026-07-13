/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pauhenr2 <pauhenr2@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/13 00:04:16 by pauhenr2          #+#    #+#             */
/*   Updated: 2026/07/13 09:26:34 by pauhenr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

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
	static char	*buf[FD_MAX];
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0 || fd >= FD_MAX)
		return (NULL);
	if (!buf[fd])
		buf[fd] = ft_calloc(1, 1);
	if (!buf[fd])
		return (NULL);
	buf[fd] = read_file_line(fd, buf[fd]);
	if (!buf[fd])
		return (NULL);
	line = find_line(buf[fd]);
	if (!line)
	{
		buf[fd] = NULL;
		return (NULL);
	}
	buf[fd] = update_buf(buf[fd]);
	return (line);
}
