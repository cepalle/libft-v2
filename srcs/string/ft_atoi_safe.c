/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi_safe.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cepalle <cepalle@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 22:35:00 by cepalle           #+#    #+#             */
/*   Updated: 2026/12/09 22:35:00 by cepalle          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <limits.h>
#include "ft_ctype.h"
#include "ft_string.h"

static void	ft_assign_signed(unsigned long long acc, int sign, int *out)
{
	if (sign < 0 && acc == (unsigned long long)INT_MAX + 1ULL)
		*out = INT_MIN;
	else if (sign < 0)
		*out = -(int)acc;
	else
		*out = (int)acc;
}

static int	ft_parse_digits(const char *str, int sign, int *out)
{
	unsigned long long	acc;
	unsigned long long	limit;
	unsigned long long	digit;

	acc = 0;
	limit = (unsigned long long)INT_MAX;
	if (sign < 0)
		limit += 1ULL;
	while (ft_isdigit((unsigned char)*str))
	{
		digit = (unsigned long long)(*str - '0');
		if (acc > (limit - digit) / 10ULL)
			return (0);
		acc = acc * 10ULL + digit;
		str++;
	}
	if (*str != '\0')
		return (0);
	ft_assign_signed(acc, sign, out);
	return (1);
}

int	ft_atoi_safe(const char *str, int *out)
{
	int	sign;

	if (!str || !out)
		return (0);
	while (ft_isspace((unsigned char)*str))
		str++;
	sign = 1;
	if (*str == '-' || *str == '+')
	{
		if (*str == '-')
			sign = -1;
		str++;
	}
	if (!ft_isdigit((unsigned char)*str))
		return (0);
	return (ft_parse_digits(str, sign, out));
}
