/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jifoo <jifoo@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 15:44:41 by jifoo             #+#    #+#             */
/*   Updated: 2026/12/21 18:31:45 by jifoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
** now_ms: current time in milliseconds (gettimeofday). -1 on error.
*/
long	now_ms(void)
{
	t_timeval	tv;

	if (gettimeofday(&tv, NULL) != 0)
		return (-1);
	return ((tv.tv_sec * 1000L) + (tv.tv_usec / 1000L));
}

/*
** deadline_in_ms: fills ts with the ABSOLUTE time "now + ms", the
** format pthread_cond_timedwait expects. Carries nanoseconds over
** into seconds.
*/
void	deadline_in_ms(t_timespec *ts, long ms)
{
	t_timeval	tv;

	gettimeofday(&tv, NULL);
	ts->tv_sec = tv.tv_sec;
	ts->tv_nsec = tv.tv_usec * 1000 + ms * 1000000;
	while (ts->tv_nsec >= 1000000000)
	{
		ts->tv_sec++;
		ts->tv_nsec -= 1000000000;
	}
}

/*
** precise_sleep: sleeps `ms` milliseconds in 0.5 ms steps, waking up
** early if the simulation stops. More accurate than one long usleep.
*/
void	precise_sleep(t_hub *hub, long ms)
{
	long	start;

	start = now_ms();
	while (!should_stop(hub) && now_ms() - start < ms)
		usleep(500);
}
