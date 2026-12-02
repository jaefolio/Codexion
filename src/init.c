/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jifoo <jifoo@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 21:20:04 by jifoo             #+#    #+#             */
/*   Updated: 2026/12/02 17:46:33 by jifoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	alloc_hub(t_hub *hub, t_params *params)
{
	if ((size_t)params->nb_coders > SIZE_MAX / sizeof(t_coder)
		|| (size_t)params->nb_coders > SIZE_MAX / sizeof(t_dongle))
		return (1);
	hub->coders = malloc(sizeof(t_coder) * params->nb_coders);
	hub->dongles = malloc(sizeof(t_dongle) * params->nb_coders);
	if (!hub->coders || !hub->dongles)
		return (1);
	return (0);
}

int	init_hub(t_hub *hub, t_params *params)
{
	hub->coders = NULL;
	hub->dongles = NULL;
	hub->params = *params;
	hub->n_mutex_initialised = 0;
	hub->log_mutex_initialised = 0;
	if (alloc_hub(hub, params) || init_dongles(hub, params)
		|| pthread_mutex_init(&hub->log_mutex, NULL) != 0)
	{
		cleanup_hub(hub, params);
		return (1);
	}
	hub->log_mutex_initialised = 1;
	init_coders(hub, params);
	return (0);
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
    if (hub->log_mutex_initialised == 0)
    {
        pthread_mutex_destroy(&hub->log_mutex);
        hub->log_mutex_initialised = 0;
    }
    hub->coders = NULL;
    hub->dongles = NULL;
}
