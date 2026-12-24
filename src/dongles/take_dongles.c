/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   take_dongles.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jifoo <jifoo@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 06:47:06 by jifoo             #+#    #+#             */
/*   Updated: 2026/12/24 06:47:06 by jifoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
** wait_my_turn: sleeps until my_turn is true or the simulation stops.
** Before sleeping it unlocks the second dongle's mutex; timedwait
** unlocks the first one, so a neighbour can always release a dongle.
** The 1 ms timeout catches cooldowns ending and the stop flag.
** Called and returns with both mutexes locked.
*/
static void	wait_my_turn(t_coder *coder, t_dongle *first, t_dongle *second)
{
	t_timespec	ts;

	while (!should_stop(coder->hub) && !my_turn(coder, first, second))
	{
		pthread_mutex_unlock(&second->mutex);
		deadline_in_ms(&ts, 1);
		pthread_cond_timedwait(&first->cond, &first->mutex, &ts);
		pthread_mutex_lock(&second->mutex);
	}
}

/*
** grab_dongles: the coder won. It leaves both queues (pop), marks both
** dongles as held, unlocks both mutexes, logs twice. Returns 0.
*/
static int	grab_dongles(t_coder *coder, t_dongle *first, t_dongle *second)
{
	heap_pop(&first->queue, coder->hub->is_edf);
	heap_pop(&second->queue, coder->hub->is_edf);
	first->held = 1;
	second->held = 1;
	pthread_mutex_unlock(&second->mutex);
	pthread_mutex_unlock(&first->mutex);
	log_status(coder, "has taken a dongle");
	log_status(coder, "has taken a dongle");
	return (0);
}

/*
** Original take_dongles (before the Norm refactor), kept for reference:
**
int take_dongles(t_coder *coder)
{
    t_timespec  ts;
    t_dongle    *first;
    t_dongle    *second;
    t_request   req;

    req = make_request(coder);
    first = &coder->hub->dongles[coder->first_dongle];
    second = &coder->hub->dongles[coder->second_dongle];
    pthread_mutex_lock(&first->mutex);
    pthread_mutex_lock(&second->mutex);
    heap_push(&first->queue, req, coder->hub->is_edf);
    heap_push(&second->queue, req, coder->hub->is_edf);
    while(!should_stop(coder->hub) && !my_turn(coder, first, second))
    {
        pthread_mutex_unlock(&second->mutex);
        deadline_in_ms(&ts, 1);
        pthread_cond_timedwait(&first->cond, &first->mutex, &ts);
        pthread_mutex_lock(&second->mutex);
    }
    if(should_stop(coder->hub))
    {
        pthread_mutex_unlock(&second->mutex);
        pthread_mutex_unlock(&first->mutex);
        return (1);
    }
    heap_pop(&first->queue, coder->hub->is_edf);
    heap_pop(&second->queue, coder->hub->is_edf);
    first->held = 1;
    second->held = 1;
    pthread_mutex_unlock(&second->mutex);
    pthread_mutex_unlock(&first->mutex);
    log_status(coder, "has taken a dongle");
    log_status(coder, "has taken a dongle");
    return (0);
}
*/

/*
** take_dongles: takes BOTH dongles or none (never holds one while
** waiting for the other: no hold-and-wait). Locks the mutexes in index
** order, joins both queues with the same request, waits for its turn.
** Returns 0 when both are taken, 1 if the simulation stopped.
*/
int	take_dongles(t_coder *coder)
{
	t_dongle	*first;
	t_dongle	*second;
	t_request	req;

	req = make_request(coder);
	first = &coder->hub->dongles[coder->first_dongle];
	second = &coder->hub->dongles[coder->second_dongle];
	pthread_mutex_lock(&first->mutex);
	pthread_mutex_lock(&second->mutex);
	heap_push(&first->queue, req, coder->hub->is_edf);
	heap_push(&second->queue, req, coder->hub->is_edf);
	wait_my_turn(coder, first, second);
	if (should_stop(coder->hub))
	{
		pthread_mutex_unlock(&second->mutex);
		pthread_mutex_unlock(&first->mutex);
		return (1);
	}
	return (grab_dongles(coder, first, second));
}

/*
** release_dongle: puts a dongle back: not held, unusable until
** now + dongle_cooldown, and wakes the coders waiting on its cond.
*/
void	release_dongle(t_hub *hub, t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->mutex);
	dongle->held = 0;
	dongle->available_at = now_ms() + hub->params.dongle_cooldown;
	pthread_cond_broadcast(&dongle->cond);
	pthread_mutex_unlock(&dongle->mutex);
}
