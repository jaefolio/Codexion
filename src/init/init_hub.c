/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_hub.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jifoo <jifoo@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 06:47:06 by jifoo             #+#    #+#             */
/*   Updated: 2026/12/24 06:47:06 by jifoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
** alloc_hub: mallocs the coders array and the dongles array (one of
** each per coder), after checking the size cannot overflow.
** Zeroes the dongles so every queue.data starts as NULL: cleanup can
** then free all queues safely even after a partial init.
** Returns 1 if an allocation fails.
*/
static int	alloc_hub(t_hub *hub, t_params *params)
{
	if ((size_t)params->nb_coders > SIZE_MAX / sizeof(t_coder)
		|| (size_t)params->nb_coders > SIZE_MAX / sizeof(t_dongle))
		return (1);
	hub->coders = malloc(sizeof(t_coder) * params->nb_coders);
	hub->dongles = malloc(sizeof(t_dongle) * params->nb_coders);
	if (!hub->coders || !hub->dongles)
		return (1);
	memset(hub->dongles, 0, sizeof(t_dongle) * params->nb_coders);
	return (0);
}

/*
** init_fields: sets every hub field to a safe starting value BEFORE
** anything can fail, so cleanup_hub always knows what exists.
** Also decides the scheduler once (is_edf) and resets the ticket counter.
*/
static void	init_fields(t_hub *hub, t_params *params)
{
	hub->coders = NULL;
	hub->dongles = NULL;
	hub->params = *params;
	hub->n_mutex_initialised = 0;
	hub->n_cond_initialised = 0;
	hub->log_mutex_initialised = 0;
	hub->state_mutex_initialised = 0;
	hub->stop_flag = 0;
	hub->started = 0;
	hub->state_changed_initialised = 0;
	hub->n_compile_initialised = 0;
	hub->is_edf = (strcmp(params->scheduler, "edf") == 0);
	hub->next_ticket = 0;
}

/*
** init_fail: frees whatever was created so far and returns 1.
** Used by init_hub for every failure path.
*/
static int	init_fail(t_hub *hub, t_params *params)
{
	cleanup_hub(hub, params);
	return (1);
}

/*
** Original init_hub (before the Norm refactor), kept for reference:
**
int	init_hub(t_hub *hub, t_params *params)
{
	hub->coders = NULL;
	hub->dongles = NULL;
	hub->params = *params;
	hub->n_mutex_initialised = 0;
	hub->n_cond_initialised = 0;
	hub->log_mutex_initialised = 0;
	hub->state_mutex_initialised = 0;
	hub->stop_flag = 0;
	hub->started = 0;
	hub->state_changed_initialised = 0;
	hub->n_compile_initialised = 0;
	hub->is_edf = (strcmp(params->scheduler, "edf") == 0);
	hub->next_ticket = 0;
	if (alloc_hub(hub, params) || init_dongles(hub, params)
		|| pthread_mutex_init(&hub->log_mutex, NULL) != 0)
	{
		cleanup_hub(hub, params);
		return (1);
	}
	hub->log_mutex_initialised = 1;
	if (pthread_cond_init(&hub->state_changed, NULL) != 0)
	{
		cleanup_hub(hub, params);
		return (1);
	}
	hub->state_changed_initialised = 1;
	if (pthread_mutex_init(&hub->state_mutex, NULL) != 0)
	{
		cleanup_hub(hub, params);
		return (1);
	}
	hub->state_mutex_initialised = 1;
	if (init_coders(hub, params))
	{
		cleanup_hub(hub, params);
		return (1);
	}
	return (0);
}
*/

/*
** init_hub: builds the whole shared state, step by step:
** arrays, dongles, log mutex, start-gate cond, state mutex, coders.
** Each "initialised" flag is set right after its step succeeds.
** On any failure, everything created so far is cleaned up.
*/
int	init_hub(t_hub *hub, t_params *params)
{
	init_fields(hub, params);
	if (alloc_hub(hub, params) || init_dongles(hub, params)
		|| pthread_mutex_init(&hub->log_mutex, NULL) != 0)
		return (init_fail(hub, params));
	hub->log_mutex_initialised = 1;
	if (pthread_cond_init(&hub->state_changed, NULL) != 0)
		return (init_fail(hub, params));
	hub->state_changed_initialised = 1;
	if (pthread_mutex_init(&hub->state_mutex, NULL) != 0)
		return (init_fail(hub, params));
	hub->state_mutex_initialised = 1;
	if (init_coders(hub, params))
		return (init_fail(hub, params));
	return (0);
}
