/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jifoo <jifoo@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 16:15:18 by jifoo             #+#    #+#             */
/*   Updated: 2026/12/23 17:44:14 by jifoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	heap_init(t_heap *h, long capacity)
{
	if (!h || capacity <= 0)
		return (1);
	h->data = malloc(sizeof(t_request) * capacity);
	if (!h->data)
	{
		h->size = 0;
		h->capacity = 0;
		return (1);
	}
	h->size = 0;
	h->capacity = capacity;
	return (0);
}

void	heap_free(t_heap *h)
{
	if (!h)
		return ;
	free(h->data);
	h->data = NULL;
	h->capacity = 0;
	h->size = 0;
}

int	heap_push(t_heap *h, t_request r, int is_edf)
{
	if (h->size >= h->capacity)
		return (1);
	h->data[h->size] = r;
	h->size++;
	sift_up(h, h->size - 1, is_edf);
	return (0);
}

int	heap_pop(t_heap *h, int is_edf)
{
	if (h->size == 0)
		return (1);
	h->data[0] = h->data[h->size - 1];
	h->size--;
	sift_down(h, 0, is_edf);
	return (0);
}

t_request	heap_peek(t_heap *h)
{
	return (h->data[0]);
}
