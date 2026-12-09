/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pf_format_char.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cepalle <cepalle@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 22:35:00 by cepalle           #+#    #+#             */
/*   Updated: 2026/12/09 22:35:00 by cepalle          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_internal.h"

static void	pf_fmt_wchar(t_pf_buf *buf, const t_pf_spec *sp, wchar_t wc)
{
	int	len;
	int	pad;

	len = pf_utf8_len(wc);
	if (len < 0)
	{
		pf_buf_flush(buf);
		buf->error = 1;
		return ;
	}
	pad = 0;
	if (sp->width > len)
		pad = sp->width - len;
	if (!sp->flag_minus)
		pf_buf_putnchar(buf, ' ', pad);
	pf_put_wchar(buf, wc);
	if (sp->flag_minus)
		pf_buf_putnchar(buf, ' ', pad);
}

void	pf_fmt_char(t_pf_buf *buf, const t_pf_spec *sp, va_list *ap)
{
	char	c;
	int		pad;

	if (sp->len == PF_LEN_L)
	{
		pf_fmt_wchar(buf, sp, (wchar_t)va_arg(*ap, wint_t));
		return ;
	}
	c = (char)(unsigned char)va_arg(*ap, int);
	pad = 0;
	if (sp->width > 1)
		pad = sp->width - 1;
	if (!sp->flag_minus)
		pf_buf_putnchar(buf, ' ', pad);
	pf_buf_putc(buf, c);
	if (sp->flag_minus)
		pf_buf_putnchar(buf, ' ', pad);
}

void	pf_fmt_percent(t_pf_buf *buf, const t_pf_spec *sp)
{
	(void)sp;
	pf_buf_putc(buf, '%');
}
