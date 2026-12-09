/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jifoo <jifoo@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 22:07:46 by jifoo             #+#    #+#             */
/*   Updated: 2026/12/09 19:05:10 by jifoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int init_thread(t_hub *hub)
{
    long    i;
    long    created;
    int     status;
    
    created = 0;
    while (created < hub->params.nb_coders)
    {
        if (pthread_create(&hub->coders[created].thread, NULL,
            coder_routine, &hub->coders[created]) != 0)
            break ;
        created++;
    }
    i = 0;
    status = (created != hub->params.nb_coders);
    if (status == 0)
    {
        hub->start_time = now_ms();
        if (hub->start_time < 0)
        {
            status = 1;
            request_stop(hub);
        }
        else
        {
            while (i < hub->params.nb_coders)
                hub->coders[i++].last_compile_start = hub->start_time;
            pthread_mutex_lock(&hub->state_mutex);
            hub->started = 1;
            pthread_cond_broadcast(&hub->state_changed);
            pthread_mutex_unlock(&hub->state_mutex);   
        }
    }
    else
        request_stop(hub);
    i = 0;
    while (i < created)
        pthread_join(hub->coders[i++].thread, NULL);
    return (status);
}
