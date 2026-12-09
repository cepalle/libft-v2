/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putstr_fd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cepalle <cepalle@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 22:35:00 by cepalle           #+#    #+#             */
/*   Updated: 2026/12/09 22:35:00 by cepalle          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include "ft_string.h"
#include "ft_io.h"

void	ft_putstr_fd(const char *s, int fd)
{
	size_t	len;
	size_t	written;
	ssize_t	ret;

	if (!s || fd < 0)
		return ;
	len = ft_strlen(s);
	written = 0;
	while (written < len)
	{
		ret = write(fd, s + written, len - written);
		if (ret <= 0)
			return ;
		written += (size_t)ret;
	}
}
