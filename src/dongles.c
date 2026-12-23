/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongles.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jifoo <jifoo@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 22:49:48 by jifoo             #+#    #+#             */
/*   Updated: 2026/12/23 18:20:27 by jifoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int  dongle_ready(t_dongle *dongle)
{
    return (dongle->held == 0 && now_ms() >= dongle->available_at);
}
int init_dongles(t_hub *hub, t_params *params)
{
    long i;

    i = 0;
    while (i < params->nb_coders)
    {
        hub->dongles[i].id = i + 1;
        hub->dongles[i].available_at = 0;
        hub->dongles[i].held = 0;
        if (heap_init(&hub->dongles[i].queue, 2) != 0)
            return (1);
        if(pthread_mutex_init(&hub->dongles[i].mutex, NULL) != 0)
            return (1);
        hub->n_mutex_initialised++;
        if(pthread_cond_init(&hub->dongles[i].cond, NULL) != 0)
            return (1);
        hub->n_cond_initialised++;
        i++;
    }
    return (0);
}
static long take_ticket(t_hub *hub)
{
    long    ticket;

    pthread_mutex_lock(&hub->state_mutex);
    ticket = hub->next_ticket;
    hub->next_ticket++;
    pthread_mutex_unlock(&hub->state_mutex);
    return (ticket);
}
static t_request make_request(t_coder *coder)
{
    t_request   req;

    req.coder_id = coder->id;
    req.ticket = take_ticket(coder->hub);
    pthread_mutex_lock(&coder->compile_mutex);
    req.deadline = coder->last_compile_start
        + coder->hub->params.time_to_burnout;
    pthread_mutex_unlock(&coder->compile_mutex);
    return (req);
}
static int  my_turn(t_coder *coder, t_dongle *first, t_dongle *second)
{
    return (dongle_ready(first) && dongle_ready(second)
        && heap_peek(&first->queue).coder_id == coder->id
        && heap_peek(&second->queue).coder_id == coder->id);
}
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

void    release_dongle(t_hub *hub, t_dongle *dongle)
{
    pthread_mutex_lock(&dongle->mutex);
    dongle->held = 0;
    dongle->available_at = now_ms() + hub->params.dongle_cooldown;
    pthread_cond_broadcast(&dongle->cond);
    pthread_mutex_unlock(&dongle->mutex);
}
