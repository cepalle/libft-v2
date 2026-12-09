/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_queue.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cepalle <cepalle@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 22:35:00 by cepalle           #+#    #+#             */
/*   Updated: 2026/12/09 22:35:00 by cepalle          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_QUEUE_H
# define FT_QUEUE_H

# include <stddef.h>

# define FT_QUEUE_INIT_CAP 8

typedef struct s_queue
{
	int		*data;
	size_t	head;
	size_t	tail;
	size_t	len;
	size_t	cap;
}	t_queue;

int		ft_queue_init(t_queue *q, size_t init_cap);
void	ft_queue_destroy(t_queue *q);
int		ft_queue_push(t_queue *q, int value);
int		ft_queue_pop(t_queue *q, int *out);
int		ft_queue_peek(const t_queue *q, int *out);
int		ft_queue_is_empty(const t_queue *q);
int		ft_queue_contains(const t_queue *q, int value);

#endif
