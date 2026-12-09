/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pf_dispatch.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cepalle <cepalle@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 22:35:00 by cepalle           #+#    #+#             */
/*   Updated: 2026/12/09 22:35:00 by cepalle          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_internal.h"

static void	pf_normalize_spec(t_pf_spec *sp)
{
	if (sp->flag_minus)
		sp->flag_zero = 0;
	if (sp->flag_plus)
		sp->flag_space = 0;
	if (sp->prec >= 0 && (sp->conv == 'd' || sp->conv == 'u'
			|| sp->conv == 'o' || sp->conv == 'x' || sp->conv == 'X'
			|| sp->conv == 'p'))
		sp->flag_zero = 0;
}

void	pf_dispatch(t_pf_buf *buf, t_pf_spec *sp, va_list *ap)
{
	if (sp->conv == '\0')
	{
		pf_buf_flush(buf);
		buf->error = 1;
		return ;
	}
	pf_normalize_spec(sp);
	if (sp->conv == 'c')
		pf_fmt_char(buf, sp, ap);
	else if (sp->conv == 's')
		pf_fmt_str(buf, sp, ap);
	else if (sp->conv == 'p')
		pf_fmt_ptr(buf, sp, ap);
	else if (sp->conv == 'd')
		pf_fmt_signed(buf, sp, ap);
	else if (sp->conv == 'u' || sp->conv == 'o'
		|| sp->conv == 'x' || sp->conv == 'X')
		pf_fmt_unsigned(buf, sp, ap);
	else if (sp->conv == '%')
		pf_fmt_percent(buf, sp);
	else
	{
		pf_buf_putc(buf, '%');
		pf_buf_putc(buf, sp->conv);
	}
}
