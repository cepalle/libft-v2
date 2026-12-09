/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cepalle <cepalle@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 22:35:00 by cepalle           #+#    #+#             */
/*   Updated: 2026/12/09 22:35:00 by cepalle          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_internal.h"

static void	pf_run_loop(t_pf_buf *buf, const char *format, va_list *ap)
{
	t_pf_spec	sp;
	size_t		i;

	i = 0;
	while (format[i] && !buf->error)
	{
		if (format[i] != '%')
		{
			pf_buf_putc(buf, format[i]);
			i++;
		}
		else
		{
			i++;
			pf_parse_spec(format, &i, &sp, ap);
			pf_dispatch(buf, &sp, ap);
		}
	}
}

int	ft_vdprintf(int fd, const char *format, va_list ap)
{
	t_pf_buf	buf;
	va_list		aq;

	if (!format || fd < 0)
		return (-1);
	pf_buf_init(&buf, fd);
	va_copy(aq, ap);
	pf_run_loop(&buf, format, &aq);
	va_end(aq);
	pf_buf_flush(&buf);
	if (buf.error)
		return (-1);
	return (buf.total);
}

int	ft_dprintf(int fd, const char *format, ...)
{
	va_list	ap;
	int		ret;

	va_start(ap, format);
	ret = ft_vdprintf(fd, format, ap);
	va_end(ap);
	return (ret);
}

int	ft_printf(const char *format, ...)
{
	va_list	ap;
	int		ret;

	va_start(ap, format);
	ret = ft_vdprintf(1, format, ap);
	va_end(ap);
	return (ret);
}
