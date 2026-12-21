/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongles.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: calebfoo <calebfoo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 22:49:48 by jifoo             #+#    #+#             */
/*   Updated: 2026/12/21 14:53:30 by calebfoo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int init_dongles(t_hub *hub, t_params *params)
{
    long i;

    i = 0;
    while (i < params->nb_coders)
    {
        hub->dongles[i].id = i + 1;
        hub->dongles[i].available_at = 0;
        hub->dongles[i].held = 0;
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

int     take_dongle(t_coder *coder, t_dongle *dongle)
{
    t_timespec  ts;
    
    pthread_mutex_lock(&dongle->mutex);
    while(!should_stop(coder->hub) && (dongle->held == 1 || now_ms() < dongle->available_at))
    {
        deadline_in_ms(&ts, 1);
        pthread_cond_timedwait(&dongle->cond, &dongle->mutex, &ts);
    }
    if(should_stop(coder->hub))
    {
        pthread_mutex_unlock(&dongle->mutex);
        return (1);
    }
    dongle->held = 1;
    pthread_mutex_unlock(&dongle->mutex);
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