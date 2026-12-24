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
** comes_before: the ordering rule. 1 if request a must be served
** before b. edf: earlier deadline first. fifo, or an edf tie: lower
** ticket (earlier arrival) first, so the order is always deterministic.
*/
int	comes_before(t_request a, t_request b, int is_edf)
{
	if (is_edf && a.deadline != b.deadline)
		return (a.deadline < b.deadline);
	return (a.ticket < b.ticket);
}

/*
** swap_req: swaps two requests inside the heap array.
*/
void	swap_req(t_request *a, t_request *b)
{
	t_request	tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

/*
** sift_up: moves the item at index i up while it comes before its
** parent ((i - 1) / 2). Used after a push.
*/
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

/*
** sift_down: moves the item at index i down, swapping with its
** smaller child (2i + 1 or 2i + 2) while that child comes before it.
** Used after a pop.
*/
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
