/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memmove.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cepalle <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2017/11/07 21:26:38 by cepalle           #+#    #+#             */
/*   Updated: 2017/11/07 21:50:12 by cepalle          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memmove(void *dst, const void *src, size_t len)
{
	char	*dst_it;
	char	*src_it;
	size_t	i;

	i = 0;
	while (i < len)
	{
		dst_it[i] = src_it[i];
		i++;
	}
	return (dst);
}
