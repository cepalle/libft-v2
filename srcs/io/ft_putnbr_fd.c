/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr_fd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cepalle <cepalle@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 22:35:00 by cepalle           #+#    #+#             */
/*   Updated: 2026/12/09 22:35:00 by cepalle          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include "ft_io.h"

void	ft_putnbr_fd(int n, int fd)
{
	char			buf[12];
	unsigned int	mag;
	size_t			i;
	ssize_t			ret;

	if (fd < 0)
		return ;
	if (n < 0)
	{
		ft_putchar_fd('-', fd);
		mag = (unsigned int)(-(n + 1)) + 1U;
	}
	else
		mag = (unsigned int)n;
	i = sizeof(buf);
	if (mag == 0)
		buf[--i] = '0';
	while (mag > 0)
	{
		buf[--i] = (char)('0' + (mag % 10));
		mag /= 10;
	}
	ret = write(fd, buf + i, sizeof(buf) - i);
	(void)ret;
}
