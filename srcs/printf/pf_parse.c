/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pf_parse.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cepalle <cepalle@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 22:35:00 by cepalle           #+#    #+#             */
/*   Updated: 2026/12/09 22:35:00 by cepalle          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <limits.h>
#include "ft_ctype.h"
#include "ft_memory.h"
#include "ft_printf_internal.h"

static void	pf_parse_flags(const char *fmt, size_t *i, t_pf_spec *sp)
{
	while (fmt[*i] == '-' || fmt[*i] == '0' || fmt[*i] == '#'
		|| fmt[*i] == '+' || fmt[*i] == ' ')
	{
		if (fmt[*i] == '-')
			sp->flag_minus = 1;
		else if (fmt[*i] == '0')
			sp->flag_zero = 1;
		else if (fmt[*i] == '#')
			sp->flag_hash = 1;
		else if (fmt[*i] == '+')
			sp->flag_plus = 1;
		else
			sp->flag_space = 1;
		(*i)++;
	}
}

static void	pf_parse_width(const char *fmt, size_t *i, t_pf_spec *sp,
				va_list *ap)
{
	int	w;

	if (fmt[*i] == '*')
	{
		(*i)++;
		w = va_arg(*ap, int);
		if (w < 0)
		{
			sp->flag_minus = 1;
			if (w == INT_MIN)
				sp->width = INT_MAX;
			else
				sp->width = -w;
		}
		else
			sp->width = w;
		return ;
	}
	while (ft_isdigit((unsigned char)fmt[*i]))
	{
		if (sp->width <= (INT_MAX - (fmt[*i] - '0')) / 10)
			sp->width = sp->width * 10 + (fmt[*i] - '0');
		(*i)++;
	}
}

static void	pf_parse_prec(const char *fmt, size_t *i, t_pf_spec *sp,
				va_list *ap)
{
	int	p;

	if (fmt[*i] != '.')
		return ;
	(*i)++;
	if (fmt[*i] == '*')
	{
		(*i)++;
		p = va_arg(*ap, int);
		if (p >= 0)
			sp->prec = p;
		return ;
	}
	sp->prec = 0;
	while (ft_isdigit((unsigned char)fmt[*i]))
	{
		if (sp->prec <= (INT_MAX - (fmt[*i] - '0')) / 10)
			sp->prec = sp->prec * 10 + (fmt[*i] - '0');
		(*i)++;
	}
}

static void	pf_parse_len(const char *fmt, size_t *i, t_pf_spec *sp)
{
	if (fmt[*i] == 'h' && fmt[*i + 1] == 'h')
		sp->len = PF_LEN_HH;
	else if (fmt[*i] == 'l' && fmt[*i + 1] == 'l')
		sp->len = PF_LEN_LL;
	else if (fmt[*i] == 'h')
		sp->len = PF_LEN_H;
	else if (fmt[*i] == 'l')
		sp->len = PF_LEN_L;
	else if (fmt[*i] == 'j')
		sp->len = PF_LEN_J;
	else if (fmt[*i] == 'z')
		sp->len = PF_LEN_Z;
	if (sp->len == PF_LEN_HH || sp->len == PF_LEN_LL)
		*i += 2;
	else if (sp->len != PF_LEN_NONE)
		(*i)++;
}

void	pf_parse_spec(const char *fmt, size_t *i, t_pf_spec *sp, va_list *ap)
{
	char	c;

	ft_bzero(sp, sizeof(*sp));
	sp->prec = -1;
	pf_parse_flags(fmt, i, sp);
	pf_parse_width(fmt, i, sp, ap);
	pf_parse_prec(fmt, i, sp, ap);
	pf_parse_len(fmt, i, sp);
	c = fmt[*i];
	if (!c)
		return ;
	(*i)++;
	if (c == 'C' || c == 'S' || c == 'D' || c == 'O' || c == 'U')
	{
		sp->len = PF_LEN_L;
		c += 32;
	}
	if (c == 'i')
		c = 'd';
	sp->conv = c;
}
