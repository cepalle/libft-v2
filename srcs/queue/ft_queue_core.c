/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_queue_core.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cepalle <cepalle@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 22:35:00 by cepalle           #+#    #+#             */
/*   Updated: 2026/12/09 22:35:00 by cepalle          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <stdint.h>
#include "ft_queue.h"

int	ft_queue_init(t_queue *q, size_t init_cap)
{
	if (!q)
		return (0);
	if (init_cap == 0)
		init_cap = FT_QUEUE_INIT_CAP;
	q->data = NULL;
	q->head = 0;
	q->tail = 0;
	q->len = 0;
	q->cap = 0;
	if (init_cap > SIZE_MAX / sizeof(int))
		return (0);
	q->data = (int *)malloc(sizeof(int) * init_cap);
	if (!q->data)
		return (0);
	q->cap = init_cap;
	return (1);
}

void	ft_queue_destroy(t_queue *q)
{
	if (!q)
		return ;
	free(q->data);
	q->data = NULL;
	q->head = 0;
	q->tail = 0;
	q->len = 0;
	q->cap = 0;
}

static int	ft_queue_grow(t_queue *q)
{
	int		*new_data;
	size_t	new_cap;
	size_t	i;

	if (q->cap == 0)
		return (ft_queue_init(q, FT_QUEUE_INIT_CAP));
	if (q->cap > SIZE_MAX / 2 / sizeof(int))
		return (0);
	new_cap = q->cap * 2;
	new_data = (int *)malloc(sizeof(int) * new_cap);
	if (!new_data)
		return (0);
	i = 0;
	while (i < q->len)
	{
		new_data[i] = q->data[(q->head + i) % q->cap];
		i++;
	}
	free(q->data);
	q->data = new_data;
	q->head = 0;
	q->tail = q->len;
	q->cap = new_cap;
	return (1);
}

int	ft_queue_push(t_queue *q, int value)
{
	if (!q)
		return (0);
	if (q->len == q->cap && !ft_queue_grow(q))
		return (0);
	q->data[q->tail] = value;
	q->tail = (q->tail + 1) % q->cap;
	q->len++;
	return (1);
}
