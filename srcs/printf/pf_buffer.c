/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pf_buffer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cepalle <cepalle@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 22:35:00 by cepalle           #+#    #+#             */
/*   Updated: 2026/12/09 22:35:00 by cepalle          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <limits.h>
#include <unistd.h>
#include "ft_memory.h"
#include "ft_printf_internal.h"

void	pf_buf_init(t_pf_buf *buf, int fd)
{
	buf->len = 0;
	buf->fd = fd;
	buf->total = 0;
	buf->error = 0;
}

void	pf_buf_flush(t_pf_buf *buf)
{
	size_t	pos;
	ssize_t	ret;

	if (buf->error || buf->len == 0)
		return ;
	pos = 0;
	while (pos < buf->len)
	{
		ret = write(buf->fd, buf->data + pos, buf->len - pos);
		if (ret <= 0)
		{
			buf->error = 1;
			buf->len = 0;
			return ;
		}
		pos += (size_t)ret;
	}
	if (buf->total > INT_MAX - (int)buf->len)
		buf->error = 1;
	else
		buf->total += (int)buf->len;
	buf->len = 0;
}

void	pf_buf_putc(t_pf_buf *buf, char c)
{
	if (buf->error)
		return ;
	if (buf->len == PF_BUF_SIZE)
		pf_buf_flush(buf);
	if (!buf->error)
		buf->data[buf->len++] = c;
}

void	pf_buf_putn(t_pf_buf *buf, const char *s, size_t n)
{
	size_t	avail;
	size_t	chunk;

	while (n > 0 && !buf->error)
	{
		if (buf->len == PF_BUF_SIZE)
			pf_buf_flush(buf);
		if (buf->error)
			return ;
		avail = PF_BUF_SIZE - buf->len;
		chunk = n;
		if (chunk > avail)
			chunk = avail;
		ft_memcpy(buf->data + buf->len, s, chunk);
		buf->len += chunk;
		s += chunk;
		n -= chunk;
	}
}

void	pf_buf_putnchar(t_pf_buf *buf, char c, int count)
{
	while (count > 0 && !buf->error)
	{
		pf_buf_putc(buf, c);
		count--;
	}
}
