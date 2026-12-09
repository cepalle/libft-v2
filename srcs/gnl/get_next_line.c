/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cepalle <cepalle@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 22:35:00 by cepalle           #+#    #+#             */
/*   Updated: 2026/12/09 22:35:00 by cepalle          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <unistd.h>
#include "ft_gnl.h"
#include "ft_string.h"

char	*gnl_strjoin_free(char *s1, const char *s2);
char	*gnl_extract_line(const char *stash);
char	*gnl_trim_stash(char *stash);

static char	**gnl_stash_slot(int fd)
{
	static char	*stash[GNL_MAX_FD];

	if (fd < 0 || fd >= GNL_MAX_FD)
		return (NULL);
	return (&stash[fd]);
}

void	gnl_clear(int fd)
{
	int		i;
	char	**slot;

	if (fd < 0)
	{
		i = 0;
		while (i < GNL_MAX_FD)
		{
			slot = gnl_stash_slot(i);
			free(*slot);
			*slot = NULL;
			i++;
		}
		return ;
	}
	slot = gnl_stash_slot(fd);
	if (!slot)
		return ;
	free(*slot);
	*slot = NULL;
}

static int	gnl_read_until_nl(int fd, char **slot)
{
	char	*buf;
	ssize_t	bytes;

	buf = (char *)malloc((size_t)GNL_BUFFER_SIZE + 1);
	if (!buf)
		return (-1);
	bytes = 0;
	while (!*slot || !ft_strchr(*slot, '\n'))
	{
		bytes = read(fd, buf, (size_t)GNL_BUFFER_SIZE);
		if (bytes <= 0)
			break ;
		buf[bytes] = '\0';
		*slot = gnl_strjoin_free(*slot, buf);
		if (!*slot)
		{
			free(buf);
			return (-1);
		}
	}
	free(buf);
	if (bytes < 0)
		return (-1);
	return (0);
}

static char	*gnl_pop_line(char **slot)
{
	char	*line;

	if (!*slot || !**slot)
	{
		free(*slot);
		*slot = NULL;
		return (NULL);
	}
	line = gnl_extract_line(*slot);
	if (!line)
	{
		free(*slot);
		*slot = NULL;
		return (NULL);
	}
	*slot = gnl_trim_stash(*slot);
	return (line);
}

char	*get_next_line(int fd)
{
	char	**slot;

	if (GNL_BUFFER_SIZE <= 0)
		return (NULL);
	slot = gnl_stash_slot(fd);
	if (!slot)
		return (NULL);
	if (!*slot || !ft_strchr(*slot, '\n'))
	{
		if (gnl_read_until_nl(fd, slot) < 0)
		{
			free(*slot);
			*slot = NULL;
			return (NULL);
		}
	}
	return (gnl_pop_line(slot));
}
