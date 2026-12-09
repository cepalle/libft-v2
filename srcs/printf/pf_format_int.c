/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pf_format_int.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cepalle <cepalle@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 22:35:00 by cepalle           #+#    #+#             */
/*   Updated: 2026/12/09 22:35:00 by cepalle          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <sys/types.h>
#include "ft_printf_internal.h"

static intmax_t	pf_read_signed(const t_pf_spec *sp, va_list *ap)
{
	if (sp->len == PF_LEN_HH)
		return ((signed char)va_arg(*ap, int));
	if (sp->len == PF_LEN_H)
		return ((short)va_arg(*ap, int));
	if (sp->len == PF_LEN_L)
		return (va_arg(*ap, long));
	if (sp->len == PF_LEN_LL)
		return (va_arg(*ap, long long));
	if (sp->len == PF_LEN_J)
		return (va_arg(*ap, intmax_t));
	if (sp->len == PF_LEN_Z)
		return (va_arg(*ap, ssize_t));
	return (va_arg(*ap, int));
}

static uintmax_t	pf_signed_prefix(intmax_t val, const t_pf_spec *sp,
						t_pf_num *num)
{
	uintmax_t	mag;

	num->prefix = "";
	num->prefix_len = 0;
	if (val < 0)
	{
		mag = (uintmax_t)(-(val + 1)) + 1ULL;
		num->prefix = "-";
		num->prefix_len = 1;
		return (mag);
	}
	if (sp->flag_plus)
		num->prefix = "+";
	else if (sp->flag_space)
		num->prefix = " ";
	if (num->prefix[0] != '\0')
		num->prefix_len = 1;
	return ((uintmax_t)val);
}

void	pf_fmt_signed(t_pf_buf *buf, const t_pf_spec *sp, va_list *ap)
{
	intmax_t	val;
	uintmax_t	mag;
	char		digits[32];
	t_pf_num	num;

	val = pf_read_signed(sp, ap);
	mag = pf_signed_prefix(val, sp, &num);
	num.digits = digits;
	num.digits_len = pf_utoa_buf(mag, 10, 0, digits);
	if (val == 0 && sp->prec == 0)
		num.digits_len = 0;
	pf_emit_number(buf, sp, &num);
}
