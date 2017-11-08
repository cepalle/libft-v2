/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memmove.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cepalle <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2017/11/07 21:26:38 by cepalle           #+#    #+#             */
/*   Updated: 2017/11/08 09:23:59 by cepalle          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

/*
 * overlaping ?
 * */

void	*ft_memmove(void *dst, const void *src, size_t len)
{
	return (ft_memcpy(dst, src, len));
}
