/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pf_utf8.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cepalle <cepalle@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 22:35:00 by cepalle           #+#    #+#             */
/*   Updated: 2026/12/09 22:35:00 by cepalle          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_internal.h"

int	pf_utf8_len(wchar_t wc)
{
	uint32_t	cp;

	cp = (uint32_t)wc;
	if (cp > 0x10FFFFU || (cp >= 0xD800U && cp <= 0xDFFFU))
		return (-1);
	if (cp <= 0x7FU)
		return (1);
	if (cp <= 0x7FFU)
		return (2);
	if (cp <= 0xFFFFU)
		return (3);
	return (4);
}

void	pf_utf8_encode(wchar_t wc, char out[4])
{
	uint32_t	cp;

	cp = (uint32_t)wc;
	if (cp <= 0x7FU)
		out[0] = (char)cp;
	else if (cp <= 0x7FFU)
	{
		out[0] = (char)(0xC0U | (cp >> 6));
		out[1] = (char)(0x80U | (cp & 0x3FU));
	}
	else if (cp <= 0xFFFFU)
	{
		out[0] = (char)(0xE0U | (cp >> 12));
		out[1] = (char)(0x80U | ((cp >> 6) & 0x3FU));
		out[2] = (char)(0x80U | (cp & 0x3FU));
	}
	else
	{
		out[0] = (char)(0xF0U | (cp >> 18));
		out[1] = (char)(0x80U | ((cp >> 12) & 0x3FU));
		out[2] = (char)(0x80U | ((cp >> 6) & 0x3FU));
		out[3] = (char)(0x80U | (cp & 0x3FU));
	}
}

int	pf_wstr_bytes(const wchar_t *ws, int max_bytes)
{
	int	total;
	int	clen;
	int	i;

	total = 0;
	i = 0;
	while (ws[i])
	{
		if (max_bytes >= 0 && total >= max_bytes)
			break ;
		clen = pf_utf8_len(ws[i]);
		if (clen < 0)
			return (-1);
		if (max_bytes >= 0 && total + clen > max_bytes)
			break ;
		total += clen;
		i++;
	}
	return (total);
}

void	pf_put_wchar(t_pf_buf *buf, wchar_t wc)
{
	char	out[4];
	int		len;

	len = pf_utf8_len(wc);
	if (len < 0)
	{
		pf_buf_flush(buf);
		buf->error = 1;
		return ;
	}
	pf_utf8_encode(wc, out);
	pf_buf_putn(buf, out, (size_t)len);
}
