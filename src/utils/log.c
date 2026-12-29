/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   log.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jifoo <jifoo@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 17:20:59 by jifoo             #+#    #+#             */
/*   Updated: 2026/12/29 15:21:44 by jifoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
** log_status: prints "timestamp id message" under log_mutex so lines
** never mix. Prints nothing once the simulation has stopped, so
** "burned out" stays the last line. The timestamp is ms since start.
** Returns 1 if the clock fails.
*/
int	log_status(t_coder *coder, const char *msg)
{
	long	now;
	long	elapsed;

	pthread_mutex_lock(&coder->hub->log_mutex);
	now = now_ms();
	if (now == -1)
	{
		pthread_mutex_unlock(&coder->hub->log_mutex);
		return (1);
	}
	elapsed = now - coder->hub->start_time;
	if (!should_stop(coder->hub))
		printf("%ld %ld %s\n", elapsed, coder->id, msg);
	pthread_mutex_unlock(&coder->hub->log_mutex);
	return (0);
}

/*
** log_compile: prints the two "has taken a dongle" lines and
** "is compiling" under a single log_mutex lock, so no other coder's
** line can appear between them.
*/
void	log_compile(t_coder *coder)
{
	long	now;

	pthread_mutex_lock(&coder->hub->log_mutex);
	now = now_ms() - coder->hub->start_time;
	if (!should_stop(coder->hub))
	{
		printf("%ld %ld has taken a dongle\n", now, coder->id);
		printf("%ld %ld has taken a dongle\n", now, coder->id);
		printf("%ld %ld is compiling\n", now, coder->id);
	}
	pthread_mutex_unlock(&coder->hub->log_mutex);
}
