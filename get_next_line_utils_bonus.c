/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pauhenr2 <pauhenr2@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/13 07:29:29 by pauhenr2          #+#    #+#             */
/*   Updated: 2026/07/13 09:26:57 by pauhenr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

void	*ft_calloc(size_t nmemb, size_t size)
{
	unsigned char	*memory;
	size_t			total;
	size_t			i;

	if (size != 0 && nmemb > ((size_t)-1) / size)
		return (NULL);
	if (size == 0 || nmemb == 0)
	{
		nmemb = 1;
		size = 1;
	}
	total = nmemb * size;
	memory = malloc(total);
	if (memory == NULL)
		return (NULL);
	i = 0;
	while (total > i)
	{
		memory[i] = 0;
		i++;
	}
	return ((void *)memory);
}

size_t	ft_strlen(const char *str)
{
	size_t	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

char	*ft_strchr(const char *str, int c)
{
	unsigned char	wanted;

	wanted = (unsigned char)c;
	if (!str)
		return (NULL);
	while (*str)
	{
		if ((unsigned char)*str == wanted)
			return ((char *)str);
		str++;
	}
	if ((unsigned char)*str == wanted)
		return ((char *)str);
	return (NULL);
}

char	*ft_substr(const char *str, unsigned int start, size_t len)
{
	char	*dst;
	size_t	size;
	size_t	i;

	size = ft_strlen(str);
	if (start >= size)
		len = 0;
	else if (len > (size - start))
		len = size - start;
	dst = malloc(len + 1);
	if (!dst)
		return (NULL);
	i = 0;
	while (str[start] && len > 0)
	{
		dst[i] = str[start];
		i++;
		start++;
		len--;
	}
	dst[i] = '\0';
	return (dst);
}

char	*unite_release_buffers(const char *buf, const char *temp_buf)
{
	char	*buf_united;
	char	*aux_s1;
	char	*aux_s2;
	char	*aux_uniter;

	buf_united = ft_calloc(ft_strlen(buf) + ft_strlen(temp_buf) + 1, 1);
	if (!buf_united)
	{
		free((char *)buf);
		return (NULL);
	}
	aux_uniter = buf_united;
	aux_s1 = (char *)buf;
	while (*aux_s1)
		*aux_uniter++ = *aux_s1++;
	aux_s2 = (char *)temp_buf;
	while (*aux_s2)
		*aux_uniter++ = *aux_s2++;
	free((char *)buf);
	return (buf_united);
}
