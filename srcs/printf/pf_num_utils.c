/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pf_num_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cepalle <cepalle@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 22:35:00 by cepalle           #+#    #+#             */
/*   Updated: 2026/12/09 22:35:00 by cepalle          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_internal.h"

int	pf_utoa_buf(uintmax_t val, int base, int upper, char *out)
{
	const char	*digits;
	char		tmp[64];
	int			i;
	int			len;

	digits = "0123456789abcdef";
	if (upper)
		digits = "0123456789ABCDEF";
	if (val == 0)
	{
		out[0] = '0';
		return (1);
	}
	i = 0;
	while (val > 0)
	{
		tmp[i++] = digits[val % (uintmax_t)base];
		val /= (uintmax_t)base;
	}
	len = 0;
	while (i > 0)
		out[len++] = tmp[--i];
	return (len);
}

static void	pf_emit_num_body(t_pf_buf *buf, const t_pf_num *num, int pzeros)
{
	pf_buf_putn(buf, num->prefix, (size_t)num->prefix_len);
	pf_buf_putnchar(buf, '0', pzeros);
	pf_buf_putn(buf, num->digits, (size_t)num->digits_len);
}

void	pf_emit_number(t_pf_buf *buf, const t_pf_spec *sp, const t_pf_num *num)
{
	int	pzeros;
	int	content_len;
	int	wpad;

	pzeros = 0;
	if (sp->prec > num->digits_len)
		pzeros = sp->prec - num->digits_len;
	content_len = num->prefix_len + pzeros + num->digits_len;
	wpad = 0;
	if (sp->width > content_len)
		wpad = sp->width - content_len;
	if (sp->flag_minus)
	{
		pf_emit_num_body(buf, num, pzeros);
		pf_buf_putnchar(buf, ' ', wpad);
	}
	else if (sp->flag_zero)
		pf_emit_num_body(buf, num, pzeros + wpad);
	else
	{
		pf_buf_putnchar(buf, ' ', wpad);
		pf_emit_num_body(buf, num, pzeros);
	}
}
