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

int heap_init(t_heap *h, long capacity)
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
void heap_free(t_heap *h)
{
    if (!h)
        return ;
    free(h->data);
    h->data = NULL;
    h->capacity = 0;
    h->size = 0;
}
static int comes_before(t_request a, t_request b, int is_edf)
{
    if (is_edf && a.deadline != b.deadline)
        return (a.deadline < b.deadline); //most urgent
    return (a.ticket < b.ticket); //fifo or edf tie-breaker
}
static void swap_req(t_request *a, t_request *b)
{
    t_request   tmp;
    
    tmp = *a;
    *a = *b;
    *b = tmp;
}
static void sift_up(t_heap *h, long i, int is_edf)
{
    long parent;
    
    while (i > 0)
    {
        parent = (i - 1) / 2;
        if (!comes_before(h->data[i], h->data[parent], is_edf))
            break ;
        swap_req(&h->data[i], &h->data[parent]);
        i = parent;
    }
}
int heap_push(t_heap *h, t_request r, int is_edf)
{
    if (h->size >= h->capacity)
        return (1);
    h->data[h->size] = r;
    h->size++;
    sift_up(h, h->size - 1, is_edf);
    return (0);
}
static void sift_down(t_heap *h, long i, int is_edf)
{
    long    left;
    long    right;
    long    best;

    while (1)
    {
        left = 2 * i + 1;
        right = 2 * i + 2;
        best = i;
        if (left < h->size && comes_before(h->data[left], h->data[best], is_edf))
            best = left;
        if (right < h->size && comes_before(h->data[right], h->data[best], is_edf))
            best = right;
        if (best == i)
            break ;
        swap_req(&h->data[i], &h->data[best]);
        i = best;
    }
}
int heap_pop(t_heap *h, int is_edf)
{
    if (h->size == 0)
        return (1);
    h->data[0] = h->data[h->size - 1];
    h->size--;
    sift_down(h, 0, is_edf);
    return (0);
}
t_request   heap_peek(t_heap *h)
{
    return(h->data[0]);
}
