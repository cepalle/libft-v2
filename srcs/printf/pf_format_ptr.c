/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pf_format_ptr.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cepalle <cepalle@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 22:35:00 by cepalle           #+#    #+#             */
/*   Updated: 2026/12/09 22:35:00 by cepalle          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_internal.h"

static void	pf_fmt_nil_ptr(t_pf_buf *buf, const t_pf_spec *sp)
{
	int	pad;

	pad = 0;
	if (sp->width > 5)
		pad = sp->width - 5;
	if (!sp->flag_minus)
		pf_buf_putnchar(buf, ' ', pad);
	pf_buf_putn(buf, "(nil)", 5);
	if (sp->flag_minus)
		pf_buf_putnchar(buf, ' ', pad);
}

void	pf_fmt_ptr(t_pf_buf *buf, const t_pf_spec *sp, va_list *ap)
{
	uintptr_t	addr;
	char		digits[32];
	t_pf_num	num;

	addr = (uintptr_t)va_arg(*ap, void *);
	if (addr == 0)
	{
		pf_fmt_nil_ptr(buf, sp);
		return ;
	}
	num.prefix = "0x";
	num.prefix_len = 2;
	num.digits = digits;
	num.digits_len = pf_utoa_buf((uintmax_t)addr, 16, 0, digits);
	pf_emit_number(buf, sp, &num);
}
