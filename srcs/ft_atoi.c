/* ************************************************************************** */
/*                                                          LE - /            */
/*                                                              /             */
/*   ft_atoi.c                                        .::    .:/ .      .::   */
/*                                                 +:+:+   +:    +:  +:+:+    */
/*   By: cepalle <marvin@le-101.fr>                 +:+   +:    +:    +:+     */
/*                                                 #+#   #+    #+    #+#      */
/*   Created: 2017/12/04 10:38:13 by cepalle      #+#   ##    ##    #+#       */
/*   Updated: 2017/12/04 10:38:14 by cepalle     ###    #+. /#+    ###.fr     */
/*                                                         /                  */
/*                                                        /                   */
/* ************************************************************************** */

#include "libft.h"

static	int		is_blank(char c)
{
	return (c == ' ' || c == '\n' || c == '\t' ||
			c == '\v' || c == '\f' || c == '\r');
}

static	size_t	nb_space_strat(const char *str)
{
	size_t	i;

	i = 0;
	while (str[i] && is_blank(str[i]))
		i++;
	return (i);
}

int				ft_atoi(const char *str)
{
	int	tot;
	int	signe;

	signe = 1;
	tot = 0;
	str += nb_space_strat(str);
	if (*str == '+')
		str++;
	else if (*str == '-')
	{
		signe = -1;
		str++;
	}
	while (ft_isdigit(*str))
	{
		tot *= 10;
		tot += *str - '0';
		str++;
	}
	return (tot * signe);
}
