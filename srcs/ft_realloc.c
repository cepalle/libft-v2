/* ************************************************************************** */
/*                                                          LE - /            */
/*                                                              /             */
/*   ft_realloc.c                                     .::    .:/ .      .::   */
/*                                                 +:+:+   +:    +:  +:+:+    */
/*   By: cepalle <marvin@le-101.fr>                 +:+   +:    +:    +:+     */
/*                                                 #+#   #+    #+    #+#      */
/*   Created: 2017/12/05 14:41:30 by cepalle      #+#   ##    ##    #+#       */
/*   Updated: 2017/12/06 18:33:14 by cepalle     ###    #+. /#+    ###.fr     */
/*                                                         /                  */
/*                                                        /                   */
/* ************************************************************************** */

#include <stdlib.h>
#include "libft.h"

void	*ft_realloc(void *pt, int sizeold, int new_size)
{
	unsigned char	*to_do;
	unsigned char	*c_pt;
	int				i;

	if (sizeold >= new_size)
		return (pt);
	to_do = (unsigned char *)ft_memalloc(sizeof(char) * new_size);
	c_pt = (unsigned char *)pt;
	i = 0;
	while (i < sizeold)
	{
		to_do[i] = c_pt[i];
		i++;
	}
	free(pt);
	return (to_do);
}
