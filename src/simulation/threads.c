/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jifoo <jifoo@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 22:07:46 by jifoo             #+#    #+#             */
/*   Updated: 2026/12/21 18:25:12 by jifoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
** create_coders: starts one thread per coder (coder_routine).
** Stops at the first pthread_create failure.
** Returns how many coder threads were actually created.
*/
static long	create_coders(t_hub *hub)
{
	long	created;

	created = 0;
	while (created < hub->params.nb_coders)
	{
		if (pthread_create(&hub->coders[created].thread, NULL,
				coder_routine, &hub->coders[created]) != 0)
			break ;
		created++;
	}
	return (created);
}

/*
** start_simulation: records start_time, sets every coder's
** last_compile_start to it, then opens the start gate (started = 1 +
** broadcast) so all threads begin at the same instant.
** Returns 1 (and requests stop) if the clock fails, else 0.
*/
static int	start_simulation(t_hub *hub)
{
	long	i;

	hub->start_time = now_ms();
	if (hub->start_time < 0)
	{
		request_stop(hub);
		return (1);
	}
	i = 0;
	while (i < hub->params.nb_coders)
		hub->coders[i++].last_compile_start = hub->start_time;
	pthread_mutex_lock(&hub->state_mutex);
	hub->started = 1;
	pthread_cond_broadcast(&hub->state_changed);
	pthread_mutex_unlock(&hub->state_mutex);
	return (0);
}

/*
** join_threads: waits for every created coder thread to finish, then
** for the monitor if it was created.
*/
static void	join_threads(t_hub *hub, long created, int monitor_created)
{
	long	i;

	i = 0;
	while (i < created)
		pthread_join(hub->coders[i++].thread, NULL);
	if (monitor_created)
		pthread_join(hub->monitor, NULL);
}

/*
** Original init_thread (before the Norm refactor), kept for reference:
**
int init_thread(t_hub *hub)
{
    long    i;
    long    created;
    int     status;
    int     monitor_created;
    
    created = 0;
    while (created < hub->params.nb_coders)
    {
        if (pthread_create(&hub->coders[created].thread, NULL,
            coder_routine, &hub->coders[created]) != 0)
            break ;
        created++;
    }
    i = 0;
    status = (created != hub->params.nb_coders 
        || pthread_create(&hub->monitor, NULL, monitor_routine, hub));
    monitor_created = (status == 0);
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
    if (monitor_created)
        pthread_join(hub->monitor, NULL);
    return (status);
}
*/

/*
** init_thread: runs the simulation.
** Creates the coders, then the monitor (only if all coders exist),
** opens the gate, or requests stop if something failed.
** Joins every thread before returning. Returns 0 on success, 1 on error.
*/
int	init_thread(t_hub *hub)
{
	long	created;
	int		status;
	int		monitor_created;

	created = create_coders(hub);
	status = (created != hub->params.nb_coders
			|| pthread_create(&hub->monitor, NULL, monitor_routine, hub));
	monitor_created = (status == 0);
	if (status == 0)
		status = start_simulation(hub);
	else
		request_stop(hub);
	join_threads(hub, created, monitor_created);
	return (status);
}
