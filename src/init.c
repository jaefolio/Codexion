/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jifoo <jifoo@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 21:20:04 by jifoo             #+#    #+#             */
/*   Updated: 2026/11/29 22:50:37 by jifoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int init_hub(t_hub *hub, t_params *params)
{
    hub->coders = NULL;
    hub->dongles = NULL;
    hub->params = *params;
    hub->n_mutex_initialised = 0;
    
    if ((size_t)params->nb_coders > SIZE_MAX / sizeof(t_coder) 
    || (size_t)params->nb_coders > SIZE_MAX / sizeof(t_dongle))
    {
        cleanup_hub(hub, params);
        return (1);
    }
    hub->coders = malloc(sizeof(t_coder) * params->nb_coders);
    hub->dongles = malloc(sizeof(t_dongle) * params->nb_coders);
    if (!hub->coders || !hub->dongles)
    {
        cleanup_hub(hub, params);
        return (1);
    }
    init_coders(hub, params);
    if (init_dongles(hub, params))
    {
        cleanup_hub(hub, params);
        return (1);
    }
    return(0);
}

void    cleanup_hub(t_hub *hub, t_params *params)
{
    long i;
    
    if (!hub || !params)
        return ;
    if (hub->coders)
        free(hub->coders);
    i = 0;
    if (hub->dongles)
    {
        while (i < hub->n_mutex_initialised)
            pthread_mutex_destroy(&hub->dongles[i++].mutex);
        free(hub->dongles);
        hub->n_mutex_initialised = 0;
    }
    
    hub->coders = NULL;
    hub->dongles = NULL;
}
