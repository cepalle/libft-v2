/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cepalle <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2017/11/07 19:12:35 by cepalle           #+#    #+#             */
/*   Updated: 2017/11/07 19:33:40 by cepalle          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strjoin(char const *s1, char const *s2)
{
	size_t	len1;
	size_t	len2;
	char	*to_do;

	len1 = ft_strlen(s1);
	len2 = ft_strlen(s2);
	if (!(to_do = ft_strnew(len1 + len2)))
		return (NULL);
	ft_strcpy(to_do, s1);
	ft_strcpy(to_do + len1, s2);
	return (to_do);
}
