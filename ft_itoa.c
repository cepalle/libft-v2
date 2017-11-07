/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cepalle <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2017/11/07 19:11:22 by cepalle           #+#    #+#             */
/*   Updated: 2017/11/07 22:07:30 by cepalle          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdlib.h>

static void	ft_itoa_aux(int n, char *dest)
{
	while (n)
	{
		*dest = n % 10 + '0';
		dest++;
		n /= 10;
	}
}

char		*ft_itoa(int n)
{
	char	*to_do;
	size_t	i;

	i = 0;
	to_do = ft_strnew(11);
	to_do[0] = '0';
	if (n == -2147483648)
	{
		to_do[i++] = '-';
		to_do[i++] = '2';
		n = 147483648;
	}
	else if (n < 0)
	{
		to_do[i++] = '-';
		n = -n;
	}
	ft_itoa_aux(n, to_do);
	if (to_do[0] == '-')
		return (ft_strrev(to_do + 1));
	return (ft_strrev(to_do));
}
