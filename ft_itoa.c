/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cepalle <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2017/11/07 19:11:22 by cepalle           #+#    #+#             */
/*   Updated: 2017/11/09 14:24:43 by cepalle          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdlib.h>

static char	*ft_strrev(char *str)
{
	size_t	sup;
	size_t	inf;
	char	tmp;

	inf = 0;
	if (!str || !*str)
		return (str);
	sup = ft_strlen(str) - 1;
	while (inf < sup)
	{
		tmp = str[inf];
		str[inf] = str[sup];
		str[sup] = tmp;
		inf++;
		sup--;
	}
	return (str);
}

static void	ft_itoa_aux(int n, char *dest)
{
	char *sav;

	sav = dest;
	while (n)
	{
		*dest = n % 10 + '0';
		dest++;
		n /= 10;
	}
	ft_strrev(sav);
}

char		*ft_itoa(int n)
{
	char	*to_do;
	size_t	i;

	i = 0;
	if (!(to_do = ft_strnew(20)))
		return (NULL);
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
	ft_itoa_aux(n, to_do + i);
	return (to_do);
}
