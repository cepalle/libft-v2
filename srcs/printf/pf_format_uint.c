/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pf_format_uint.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cepalle <cepalle@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 22:35:00 by cepalle           #+#    #+#             */
/*   Updated: 2026/12/09 22:35:00 by cepalle          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_internal.h"

static uintmax_t	pf_read_unsigned(const t_pf_spec *sp, va_list *ap)
{
	if (sp->len == PF_LEN_HH)
		return ((unsigned char)va_arg(*ap, unsigned int));
	if (sp->len == PF_LEN_H)
		return ((unsigned short)va_arg(*ap, unsigned int));
	if (sp->len == PF_LEN_L)
		return (va_arg(*ap, unsigned long));
	if (sp->len == PF_LEN_LL)
		return (va_arg(*ap, unsigned long long));
	if (sp->len == PF_LEN_J)
		return (va_arg(*ap, uintmax_t));
	if (sp->len == PF_LEN_Z)
		return (va_arg(*ap, size_t));
	return (va_arg(*ap, unsigned int));
}

static void	pf_set_uint_prefix(uintmax_t val, const t_pf_spec *sp,
				t_pf_num *num)
{
	num->prefix = "";
	num->prefix_len = 0;
	if (!sp->flag_hash)
		return ;
	if (sp->conv == 'x' && val != 0)
		num->prefix = "0x";
	else if (sp->conv == 'X' && val != 0)
		num->prefix = "0X";
	else if (sp->conv == 'o' && (num->digits_len == 0
			|| (val != 0 && sp->prec <= num->digits_len)))
	{
		num->prefix = "0";
		num->prefix_len = 1;
		return ;
	}
	if (num->prefix[0] != '\0')
		num->prefix_len = 2;
}

void	pf_fmt_unsigned(t_pf_buf *buf, const t_pf_spec *sp, va_list *ap)
{
	uintmax_t	val;
	int			base;
	char		digits[32];
	t_pf_num	num;

	val = pf_read_unsigned(sp, ap);
	base = 10;
	if (sp->conv == 'o')
		base = 8;
	else if (sp->conv == 'x' || sp->conv == 'X')
		base = 16;
	num.digits = digits;
	num.digits_len = pf_utoa_buf(val, base, sp->conv == 'X', digits);
	if (val == 0 && sp->prec == 0)
		num.digits_len = 0;
	pf_set_uint_prefix(val, sp, &num);
	pf_emit_number(buf, sp, &num);
}
