/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jifoo <jifoo@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 06:47:06 by jifoo             #+#    #+#             */
/*   Updated: 2026/12/24 06:47:06 by jifoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
** The "if (hub->coders)" block of the original cleanup_hub, unchanged.
*/
static void	destroy_coders(t_hub *hub)
{
	long	i;

	if (hub->coders)
	{
		i = 0;
		while (i < hub->n_compile_initialised)
			pthread_mutex_destroy(&hub->coders[i++].compile_mutex);
		free(hub->coders);
		hub->n_compile_initialised = 0;
	}
}

/*
** The "if (hub->dongles)" block of the original cleanup_hub, unchanged.
*/
static void	destroy_dongles(t_hub *hub)
{
	long	i;

	if (hub->dongles)
	{
		i = 0;
		while (i < hub->n_mutex_initialised)
			pthread_mutex_destroy(&hub->dongles[i++].mutex);
		i = 0;
		while (i < hub->n_cond_initialised)
			pthread_cond_destroy(&hub->dongles[i++].cond);
		i = 0;
		while (i < hub->params.nb_coders)
			heap_free(&hub->dongles[i++].queue);
		free(hub->dongles);
		hub->n_mutex_initialised = 0;
		hub->n_cond_initialised = 0;
	}
}

/*
** The three log/state mutex and cond blocks of the original cleanup_hub.
*/
static void	destroy_hub_locks(t_hub *hub)
{
	if (hub->log_mutex_initialised == 1)
	{
		pthread_mutex_destroy(&hub->log_mutex);
		hub->log_mutex_initialised = 0;
	}
	if (hub->state_mutex_initialised == 1)
	{
		pthread_mutex_destroy(&hub->state_mutex);
		hub->state_mutex_initialised = 0;
	}
	if (hub->state_changed_initialised == 1)
	{
		pthread_cond_destroy(&hub->state_changed);
		hub->state_changed_initialised = 0;
	}
}

/*
** Original cleanup_hub (before the Norm refactor), kept for reference:
**
void    cleanup_hub(t_hub *hub, t_params *params)
{
    long i;
    
    if (!hub || !params)
        return ;
    if (hub->coders)
	{
		i = 0;
		while (i < hub->n_compile_initialised)
			pthread_mutex_destroy(&hub->coders[i++].compile_mutex);
		free(hub->coders);
		hub->n_compile_initialised = 0;
	}
    if (hub->dongles)
    {
		i = 0;
        while (i < hub->n_mutex_initialised)
            pthread_mutex_destroy(&hub->dongles[i++].mutex);
		i = 0;	
		while (i < hub->n_cond_initialised)
			pthread_cond_destroy(&hub->dongles[i++].cond);
		i = 0;
		while (i < hub->params.nb_coders)
			heap_free(&hub->dongles[i++].queue);
        free(hub->dongles);
        hub->n_mutex_initialised = 0;
		hub->n_cond_initialised = 0;
    }
    if (hub->log_mutex_initialised == 1)
    {
        pthread_mutex_destroy(&hub->log_mutex);
        hub->log_mutex_initialised = 0;
    }
	if (hub->state_mutex_initialised == 1)
    {
        pthread_mutex_destroy(&hub->state_mutex);
        hub->state_mutex_initialised = 0;
    }
	if (hub->state_changed_initialised == 1)
    {
        pthread_cond_destroy(&hub->state_changed);
        hub->state_changed_initialised = 0;
    }
    hub->coders = NULL;
    hub->dongles = NULL;
}
*/

void	cleanup_hub(t_hub *hub, t_params *params)
{
	if (!hub || !params)
		return ;
	destroy_coders(hub);
	destroy_dongles(hub);
	destroy_hub_locks(hub);
	hub->coders = NULL;
	hub->dongles = NULL;
}
