/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memccpy.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cepalle <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2017/11/07 21:01:53 by cepalle           #+#    #+#             */
/*   Updated: 2017/11/09 15:48:20 by cepalle          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memccpy(void *dst, const void *src,
		int c, size_t n)
{
	unsigned char	cc;
	unsigned char	*dst_it;
	unsigned char	*src_it;
	size_t			i;

	cc = (unsigned char)c;
	dst_it = (unsigned char *)dst;
	src_it = (unsigned char *)src;
	i = 0;
	while (i < n)
	{
		dst_it[i] = src_it[i];
		if (src_it[i] == cc)
			return (dst_it + i);
		i++;
	}
	return (NULL);
}
