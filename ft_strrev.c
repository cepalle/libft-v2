/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrev.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cepalle <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2017/11/07 19:53:38 by cepalle           #+#    #+#             */
/*   Updated: 2017/11/07 20:40:43 by cepalle          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strrev(char *str)
{
	size_t	sup;
	size_t	inf;
	char	tmp;

	inf = 0;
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
