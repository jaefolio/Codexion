/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jifoo <jifoo@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 06:47:06 by jifoo             #+#    #+#             */
/*   Updated: 2026/12/24 06:47:06 by jifoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
** These four helpers were "static" in heap.c. They are now shared
** (prototypes in codexion.h) because heap.c uses them and a .c file
** may hold at most 5 functions. Their bodies are unchanged.
**
** comes_before: edf -> most urgent deadline first;
** fifo, or an edf tie -> lowest ticket (earliest arrival) first.
*/
int	comes_before(t_request a, t_request b, int is_edf)
{
	if (is_edf && a.deadline != b.deadline)
		return (a.deadline < b.deadline);
	return (a.ticket < b.ticket);
}

void	swap_req(t_request *a, t_request *b)
{
	t_request	tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

void	sift_up(t_heap *h, long i, int is_edf)
{
	long	parent;

	while (i > 0)
	{
		parent = (i - 1) / 2;
		if (!comes_before(h->data[i], h->data[parent], is_edf))
			break ;
		swap_req(&h->data[i], &h->data[parent]);
		i = parent;
	}
}

void	sift_down(t_heap *h, long i, int is_edf)
{
	long	left;
	long	right;
	long	best;

	while (1)
	{
		left = 2 * i + 1;
		right = 2 * i + 2;
		best = i;
		if (left < h->size
			&& comes_before(h->data[left], h->data[best], is_edf))
			best = left;
		if (right < h->size
			&& comes_before(h->data[right], h->data[best], is_edf))
			best = right;
		if (best == i)
			break ;
		swap_req(&h->data[i], &h->data[best]);
		i = best;
	}
}
