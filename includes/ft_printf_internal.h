/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_internal.h                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cepalle <cepalle@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 22:35:00 by cepalle           #+#    #+#             */
/*   Updated: 2026/12/09 22:35:00 by cepalle          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_INTERNAL_H
# define FT_PRINTF_INTERNAL_H

# include <stddef.h>
# include <stdint.h>
# include <stdarg.h>
# include <wchar.h>
# include "ft_printf.h"

# define PF_BUF_SIZE 1024

typedef enum e_pf_len
{
	PF_LEN_NONE,
	PF_LEN_HH,
	PF_LEN_H,
	PF_LEN_L,
	PF_LEN_LL,
	PF_LEN_J,
	PF_LEN_Z
}	t_pf_len;

typedef struct s_pf_buf
{
	char	data[PF_BUF_SIZE];
	size_t	len;
	int		fd;
	int		total;
	int		error;
}	t_pf_buf;

typedef struct s_pf_spec
{
	int			flag_minus;
	int			flag_zero;
	int			flag_hash;
	int			flag_plus;
	int			flag_space;
	int			width;
	int			prec;
	t_pf_len	len;
	char		conv;
}	t_pf_spec;

typedef struct s_pf_num
{
	const char	*prefix;
	const char	*digits;
	int			prefix_len;
	int			digits_len;
}	t_pf_num;

void	pf_buf_init(t_pf_buf *buf, int fd);
void	pf_buf_flush(t_pf_buf *buf);
void	pf_buf_putc(t_pf_buf *buf, char c);
void	pf_buf_putn(t_pf_buf *buf, const char *s, size_t n);
void	pf_buf_putnchar(t_pf_buf *buf, char c, int count);

void	pf_parse_spec(const char *fmt, size_t *i, t_pf_spec *sp,
			va_list *ap);
void	pf_dispatch(t_pf_buf *buf, t_pf_spec *sp, va_list *ap);

int		pf_utoa_buf(uintmax_t val, int base, int upper, char *out);
void	pf_emit_number(t_pf_buf *buf, const t_pf_spec *sp,
			const t_pf_num *num);

void	pf_fmt_signed(t_pf_buf *buf, const t_pf_spec *sp, va_list *ap);
void	pf_fmt_unsigned(t_pf_buf *buf, const t_pf_spec *sp, va_list *ap);
void	pf_fmt_ptr(t_pf_buf *buf, const t_pf_spec *sp, va_list *ap);
void	pf_fmt_char(t_pf_buf *buf, const t_pf_spec *sp, va_list *ap);
void	pf_fmt_percent(t_pf_buf *buf, const t_pf_spec *sp);
void	pf_fmt_str(t_pf_buf *buf, const t_pf_spec *sp, va_list *ap);

int		pf_utf8_len(wchar_t wc);
void	pf_utf8_encode(wchar_t wc, char out[4]);
int		pf_wstr_bytes(const wchar_t *ws, int max_bytes);
void	pf_put_wchar(t_pf_buf *buf, wchar_t wc);

#endif
