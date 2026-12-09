/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_queue_ops.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cepalle <cepalle@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 22:35:00 by cepalle           #+#    #+#             */
/*   Updated: 2026/12/09 22:35:00 by cepalle          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_queue.h"

int	ft_queue_pop(t_queue *q, int *out)
{
	if (!q || q->len == 0)
		return (0);
	if (out)
		*out = q->data[q->head];
	q->head = (q->head + 1) % q->cap;
	q->len--;
	return (1);
}

int	ft_queue_peek(const t_queue *q, int *out)
{
	if (!q || q->len == 0)
		return (0);
	if (out)
		*out = q->data[q->head];
	return (1);
}

int	ft_queue_is_empty(const t_queue *q)
{
	if (!q || q->len == 0)
		return (1);
	return (0);
}

int	ft_queue_contains(const t_queue *q, int value)
{
	size_t	i;

	if (!q)
		return (0);
	i = 0;
	while (i < q->len)
	{
		if (q->data[(q->head + i) % q->cap] == value)
			return (1);
		i++;
	}
	return (0);
}
