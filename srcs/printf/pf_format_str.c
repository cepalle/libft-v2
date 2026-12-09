/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pf_format_str.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cepalle <cepalle@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 22:35:00 by cepalle           #+#    #+#             */
/*   Updated: 2026/12/09 22:35:00 by cepalle          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_string.h"
#include "ft_printf_internal.h"

static void	pf_emit_str_pad(t_pf_buf *buf, const t_pf_spec *sp, int len,
				const char *s)
{
	int	pad;

	pad = 0;
	if (sp->width > len)
		pad = sp->width - len;
	if (sp->flag_minus)
	{
		pf_buf_putn(buf, s, (size_t)len);
		pf_buf_putnchar(buf, ' ', pad);
	}
	else
	{
		pf_buf_putnchar(buf, ' ', pad);
		pf_buf_putn(buf, s, (size_t)len);
	}
}

static void	pf_emit_wchars(t_pf_buf *buf, const wchar_t *ws, int bytes)
{
	int	emitted;
	int	clen;

	emitted = 0;
	while (*ws && !buf->error)
	{
		clen = pf_utf8_len(*ws);
		if (clen < 0 || emitted + clen > bytes)
			break ;
		pf_put_wchar(buf, *ws);
		emitted += clen;
		ws++;
	}
}

static void	pf_emit_null_str(t_pf_buf *buf, const t_pf_spec *sp)
{
	if (sp->prec >= 0 && sp->prec < 6)
		pf_emit_str_pad(buf, sp, 0, "");
	else
		pf_emit_str_pad(buf, sp, 6, "(null)");
}

static void	pf_fmt_wstr(t_pf_buf *buf, const t_pf_spec *sp, const wchar_t *ws)
{
	int	bytes;
	int	pad;

	if (!ws)
	{
		pf_emit_null_str(buf, sp);
		return ;
	}
	bytes = pf_wstr_bytes(ws, sp->prec);
	if (bytes < 0)
	{
		pf_buf_flush(buf);
		buf->error = 1;
		return ;
	}
	pad = 0;
	if (sp->width > bytes)
		pad = sp->width - bytes;
	if (!sp->flag_minus)
		pf_buf_putnchar(buf, ' ', pad);
	pf_emit_wchars(buf, ws, bytes);
	if (sp->flag_minus)
		pf_buf_putnchar(buf, ' ', pad);
}

void	pf_fmt_str(t_pf_buf *buf, const t_pf_spec *sp, va_list *ap)
{
	const char	*s;
	int			len;

	if (sp->len == PF_LEN_L)
	{
		pf_fmt_wstr(buf, sp, va_arg(*ap, const wchar_t *));
		return ;
	}
	s = va_arg(*ap, const char *);
	if (!s)
	{
		pf_emit_null_str(buf, sp);
		return ;
	}
	if (sp->prec >= 0)
		len = (int)ft_strnlen(s, (size_t)sp->prec);
	else
		len = (int)ft_strlen(s);
	pf_emit_str_pad(buf, sp, len, s);
}
