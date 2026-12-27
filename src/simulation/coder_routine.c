/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_routine.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jifoo <jifoo@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 06:47:06 by jifoo             #+#    #+#             */
/*   Updated: 2026/12/27 14:49:26 by jifoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
** release_both: puts both dongles back on the table (each one starts
** its cooldown and wakes the coders waiting for it).
*/
static void	release_both(t_coder *coder, long first, long second)
{
	release_dongle(coder->hub, &coder->hub->dongles[second]);
	release_dongle(coder->hub, &coder->hub->dongles[first]);
}

/*
** lone_coder: the 1-coder case. There is only one dongle and compiling
** needs two, so the coder can never compile: it takes its dongle,
** then waits until the monitor declares the burnout.
*/
static void	*lone_coder(t_coder *coder)
{
	log_status(coder, "has taken a dongle");
	precise_sleep(coder->hub, coder->hub->params.time_to_burnout);
	return (NULL);
}

/*
** compile_phase: records the compile start (burnout is measured from
** here, under compile_mutex because the monitor reads it), compiles,
** counts the compile, then releases both dongles.
*/
static void	compile_phase(t_coder *coder)
{
	pthread_mutex_lock(&coder->compile_mutex);
	coder->last_compile_start = now_ms();
	pthread_mutex_unlock(&coder->compile_mutex);
	log_status(coder, "is compiling");
	precise_sleep(coder->hub, coder->hub->params.time_to_compile);
	pthread_mutex_lock(&coder->compile_mutex);
	coder->n_compiles++;
	pthread_mutex_unlock(&coder->compile_mutex);
    log_status(coder, "is debugging");
	release_both(coder, coder->first_dongle, coder->second_dongle);
}

/*
** rest_phase: debugging then refactoring, without any dongle.
*/
static void	rest_phase(t_coder *coder)
{
	precise_sleep(coder->hub, coder->hub->params.time_to_debug);
	log_status(coder, "is refactoring");
	precise_sleep(coder->hub, coder->hub->params.time_to_refactor);
}

/*
** Original coder_routine (before the Norm refactor), kept for reference:
**
void    *coder_routine(void *arg)
{
    t_coder *coder;

    coder = (t_coder *)arg;
    pthread_mutex_lock(&coder->hub->state_mutex);
    while (!(coder->hub->started) && !(coder->hub->stop_flag))
        pthread_cond_wait(&coder->hub->state_changed, 
            &coder->hub->state_mutex);
    pthread_mutex_unlock(&coder->hub->state_mutex);
    if (should_stop(coder->hub))
        return (NULL);
    if (coder->id % 2 == 0)
        precise_sleep(coder->hub, 1);
    if (coder->hub->params.nb_coders == 1)
    {
        log_status(coder, "has taken a dongle");
        precise_sleep(coder->hub, coder->hub->params.time_to_burnout);
        return (NULL);
    }
    while (!should_stop(coder->hub))
    {
        if (take_dongles(coder) != 0)
            break ;
        pthread_mutex_lock(&coder->compile_mutex);
        coder->last_compile_start = now_ms();
        pthread_mutex_unlock(&coder->compile_mutex);
        log_status(coder, "is compiling");
        precise_sleep(coder->hub, coder->hub->params.time_to_compile);
        pthread_mutex_lock(&coder->compile_mutex);
        coder->n_compiles++;
        pthread_mutex_unlock(&coder->compile_mutex);
        release_both(coder, coder->first_dongle, coder->second_dongle);
        log_status(coder, "is debugging");
        precise_sleep(coder->hub, coder->hub->params.time_to_debug);
        log_status(coder, "is refactoring");
        precise_sleep(coder->hub, coder->hub->params.time_to_refactor);
    }
    return (NULL);
}
*/

/*
** coder_routine: the life of one coder thread.
** Waits at the start gate. Even coders wait 1 ms so odd coders take
** their tickets first: the first round alternates, so no waiting
** chains form. Then it loops: take both dongles -> compile ->
** debug -> refactor, until the simulation stops.
*/
void	*coder_routine(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *)arg;
	wait_for_start(coder->hub);
	if (should_stop(coder->hub))
		return (NULL);
	if (coder->id % 2 == 0)
		precise_sleep(coder->hub, 1);
	if (coder->hub->params.nb_coders == 1)
		return (lone_coder(coder));
	while (!should_stop(coder->hub))
	{
		if (take_dongles(coder) != 0)
			break ;
		compile_phase(coder);
		rest_phase(coder);
	}
	return (NULL);
}
