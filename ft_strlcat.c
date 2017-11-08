/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cepalle <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2017/11/08 08:38:42 by cepalle           #+#    #+#             */
/*   Updated: 2017/11/08 10:02:43 by cepalle          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static size_t	min(size_t a, size_t b)
{
	return (a < b ? b : a);
}

size_t			ft_strlcat(char * restrict dst, const char * restrict src,
		size_t size)
{
	size_t to_return;
	size_t len_dst;

	len_dst = ft_strlen(dst);
	to_return = min(len_dst, size) + ft_strlen(src);
	if (len_dst >= size)
		return to_return;
	ft_strncpy(dst + len_dst, src, size - len_dst);
	return to_return;
}
