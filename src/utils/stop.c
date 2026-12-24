/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stop.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jifoo <jifoo@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 15:51:08 by calebfoo          #+#    #+#             */
/*   Updated: 2026/12/09 18:49:15 by jifoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
** should_stop: reads the shared stop flag under state_mutex.
*/
int	should_stop(t_hub *hub)
{
	int	stop;

	pthread_mutex_lock(&hub->state_mutex);
	stop = hub->stop_flag;
	pthread_mutex_unlock(&hub->state_mutex);
	return (stop);
}

/*
** request_stop: sets the stop flag under state_mutex and wakes any
** thread still waiting at the start gate.
*/
void	request_stop(t_hub *hub)
{
	pthread_mutex_lock(&hub->state_mutex);
	hub->stop_flag = 1;
	pthread_cond_broadcast(&hub->state_changed);
	pthread_mutex_unlock(&hub->state_mutex);
}

/*
** wait_for_start: the start gate. Blocks until the main thread opens
** it (started = 1) or the simulation is stopped.
** Used by every coder thread and by the monitor.
*/
void	wait_for_start(t_hub *hub)
{
	pthread_mutex_lock(&hub->state_mutex);
	while (!(hub->started) && !(hub->stop_flag))
		pthread_cond_wait(&hub->state_changed, &hub->state_mutex);
	pthread_mutex_unlock(&hub->state_mutex);
}
