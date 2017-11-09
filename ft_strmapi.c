/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strmapi.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cepalle <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2017/11/07 19:12:49 by cepalle           #+#    #+#             */
/*   Updated: 2017/11/09 14:30:30 by cepalle          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strmapi(char const *s, char (*f)(unsigned int, char))
{
	size_t	i;
	size_t	len;
	char	*to_do;

	if (!s)
		return (NULL);
	i = 0;
	len = ft_strlen(s);
	if (!(to_do = ft_strnew(len)))
		return (NULL);
	while (i < len)
	{
		to_do[i] = f((unsigned int)i, s[i]);
		i++;
	}
	return (to_do);
}
