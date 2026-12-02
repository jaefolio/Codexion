/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jifoo <jifoo@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 22:07:46 by jifoo             #+#    #+#             */
/*   Updated: 2026/12/02 16:59:33 by jifoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int init_thread(t_hub *hub)
{
    long    i;
    long    created;
    
    hub->start_time = now_ms();
    if (hub->start_time < 0)
        return (1);
    created = 0;
    while (created < hub->params.nb_coders)
    {
        hub->coders[created].last_compile_start = hub->start_time;
        if (pthread_create(&hub->coders[created].thread, NULL,
            coder_routine, &hub->coders[created]) != 0)
            break ;
        created++;
    }
    i = 0;
    while (i < created)
        pthread_join(hub->coders[i++].thread, NULL);
    return (created != hub->params.nb_coders);
}