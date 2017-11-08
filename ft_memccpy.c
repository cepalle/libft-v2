/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memccpy.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cepalle <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2017/11/07 21:01:53 by cepalle           #+#    #+#             */
/*   Updated: 2017/11/08 11:06:22 by cepalle          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memccpy(void *dst, const void *src,
		int c, size_t n)
{
	unsigned char	cc;
	char			*dst_it;
	char			*src_it;
	size_t			i;

	i = 0;
	cc = (unsigned char)c;
	dst_it = (char *)dst;
	src_it = (char *)src;
	while (i < n)
	{
		if (src_it[i] == cc)
			return (dst_it + i);
		dst_it[i] = src_it[i];
		i++;
	}
	return (NULL);
}
