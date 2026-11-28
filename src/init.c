/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jifoo <jifoo@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 21:20:04 by jifoo             #+#    #+#             */
/*   Updated: 2026/11/29 01:19:04 by jifoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int init_hub(t_hub *hub, t_params *params)
{
    hub->coders = NULL;
    hub->dongles = NULL;
    hub->params = *params;
    hub->n_mutex_initialised = 0;
    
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
    int i;
    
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

int init_coders(t_hub *hub, t_params *params)
{
    long i;

    i = 0;
    while (i < params->nb_coders)
    {
        hub->coders[i].id = i + 1;
        hub->coders[i].n_compiles = 0;
        hub->coders[i].last_compile_start = 0;
        printf("coder id: %d\n", hub->coders[i].id);
        printf("n compiles: %ld\n", hub->coders[i].n_compiles);
        printf("last compile start: %ld\n", hub->coders[i].last_compile_start);
        i++;
    }
    return (0);
}

int init_dongles(t_hub *hub, t_params *params)
{
    long i;

    i = 0;
    while (i < params->nb_coders)
    {
        hub->dongles[i].id = i + 1;
        if(pthread_mutex_init(&hub->dongles[i].mutex, NULL) != 0)
            return (1);
        hub->n_mutex_initialised++;
        printf("dongle id: %d\n", hub->dongles[i].id);
        printf("n_mutex_init: %d\n", hub->n_mutex_initialised);
        i++;
    }
    return (0);
}