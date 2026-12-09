/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cepalle <cepalle@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 22:35:00 by cepalle           #+#    #+#             */
/*   Updated: 2026/12/09 22:35:00 by cepalle          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_string.h"

static size_t	ft_num_len(unsigned int mag, int is_neg)
{
	size_t	len;

	len = 1;
	if (is_neg)
		len++;
	while (mag >= 10)
	{
		mag /= 10;
		len++;
	}
	return (len);
}

char	*ft_itoa(int n)
{
	char			*str;
	unsigned int	mag;
	int				is_neg;
	size_t			len;

	is_neg = (n < 0);
	if (n < 0)
		mag = (unsigned int)(-(n + 1)) + 1U;
	else
		mag = (unsigned int)n;
	len = ft_num_len(mag, is_neg);
	str = ft_strnew(len);
	if (!str)
		return (NULL);
	while (len > 0)
	{
		len--;
		str[len] = (char)('0' + (mag % 10));
		mag /= 10;
	}
	if (is_neg)
		str[0] = '-';
	return (str);
}
