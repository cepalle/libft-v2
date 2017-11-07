/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strmap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cepalle <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2017/11/07 19:12:45 by cepalle           #+#    #+#             */
/*   Updated: 2017/11/07 19:34:01 by cepalle          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strmap(char const *s, char (*f)(char))
{
	size_t	i;
	size_t	len;
	char	*to_do;

	i = 0;
	len = ft_strlen(s);
	to_do = ft_strnew(len);
	while (i < len)
	{
		to_do[i] = f(s[i]);
		i++;
	}
	return (to_do);
}
