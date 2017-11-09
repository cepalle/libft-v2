/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cepalle <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2017/11/07 19:14:54 by cepalle           #+#    #+#             */
/*   Updated: 2017/11/09 12:33:46 by cepalle          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int		is_space(char c)
{
	return (c == ' ' || c == '\n' || c == '\t');
}

static size_t	nb_space_start(char const *str)
{
	size_t	i;

	i = 0;
	while (is_space(str[i]))
		i++;
	return (i);
}

static size_t	nb_space_end(char const *str)
{
	size_t	i;
	size_t	len;

	len = ft_strlen(str);
	i = 0;
	while (i < len && is_space(str[len - 1 - i]))
		i++;
	return (i);
}

static char		*ft_strncpy_aux(char *dest, const char *src, size_t n)
{
	size_t	i;

	i = 0;
	while (i < n)
	{
		dest[i] = src[i];
		if (!src[i])
			return (dest);
		i++;
	}
	dest[i] = '\0';
	return (dest);
}

char			*ft_strtrim(char const *s)
{
	size_t	len;
	size_t	start;
	size_t	space_end;
	char	*ss;

	ss = (char *)s;
	len = strlen(s);
	start = nb_space_start(s);
	space_end = nb_space_end(s);
	if (start + space_end >= len)
	{
		ss[0] = '\0';
		return ss;
	}
	if (!start && !space_end)
		return (ss);
	return (ft_strncpy_aux(ss, ss + start, len - start - space_end));
}
