/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jifoo <jifoo@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 17:15:50 by calebfoo          #+#    #+#             */
/*   Updated: 2026/12/21 18:15:26 by jifoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
** Body of the original inner "for each coder" loop, unchanged.
** Returns 1 if coder i burned out (stop requested and message printed).
** Sets *all_done to 0 if coder i has not compiled enough times yet.
*/
static int	check_coder(t_hub *hub, long i, int *all_done)
{
	long	last;
	long	count;
	long	now;

	pthread_mutex_lock(&hub->coders[i].compile_mutex);
	last = hub->coders[i].last_compile_start;
	count = hub->coders[i].n_compiles;
	pthread_mutex_unlock(&hub->coders[i].compile_mutex);
	now = now_ms();
	if (now - last >= hub->params.time_to_burnout)
	{
		pthread_mutex_lock(&hub->log_mutex);
		request_stop(hub);
		printf("%ld %ld burned out\n", now - hub->start_time,
			hub->coders[i].id);
		pthread_mutex_unlock(&hub->log_mutex);
		return (1);
	}
	if (count < hub->params.nb_compiles_required)
		*all_done = 0;
	return (0);
}

/*
** One pass of the original outer loop (everything except usleep).
** Returns 1 when the monitor must stop (burnout or everyone done).
*/
static int	monitor_round(t_hub *hub)
{
	long	i;
	int		all_done;

	all_done = 1;
	i = 0;
	while (i < hub->params.nb_coders)
	{
		if (check_coder(hub, i, &all_done))
			return (1);
		i++;
	}
	if (all_done)
	{
		request_stop(hub);
		return (1);
	}
	return (0);
}

/*
** Original monitor_routine (before the Norm refactor), kept for reference:
**
void    *monitor_routine(void *arg)
{
    t_hub   *hub;
    long    last;
    long    count;
    long    i;
    long    now;
    int     all_done;

    hub = (t_hub *)arg;
    pthread_mutex_lock(&hub->state_mutex);
    while (!(hub->started) && !(hub->stop_flag))
        pthread_cond_wait(&hub->state_changed, &hub->state_mutex);
    pthread_mutex_unlock(&hub->state_mutex);
    if (should_stop(hub))
        return (NULL);
    while (!should_stop(hub))
    {
        all_done = 1;
        i = 0;
        while (i < hub->params.nb_coders)
        {
            pthread_mutex_lock(&hub->coders[i].compile_mutex);
            last = hub->coders[i].last_compile_start;
            count = hub->coders[i].n_compiles;
            pthread_mutex_unlock(&hub->coders[i].compile_mutex);
            now = now_ms();
            if (now - last >= hub->params.time_to_burnout)
            {
                pthread_mutex_lock(&hub->log_mutex);
                request_stop(hub);
                printf("%ld %ld burned out\n", now - hub->start_time,
                    hub->coders[i].id);
                pthread_mutex_unlock(&hub->log_mutex);
                return (NULL);
            }
            if (count < hub->params.nb_compiles_required)
                all_done = 0;
            i++;
        }
        if (all_done)
        {
            request_stop(hub);
            return (NULL);
        }
        usleep(500);
    }
    return (NULL);
}
*/

void	*monitor_routine(void *arg)
{
	t_hub	*hub;

	hub = (t_hub *)arg;
	wait_for_start(hub);
	if (should_stop(hub))
		return (NULL);
	while (!should_stop(hub))
	{
		if (monitor_round(hub))
			return (NULL);
		usleep(500);
	}
	return (NULL);
}
