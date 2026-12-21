/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coders.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jifoo <jifoo@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 22:49:59 by jifoo             #+#    #+#             */
/*   Updated: 2026/12/21 18:34:47 by jifoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int init_coders(t_hub *hub, t_params *params)
{
    long i;

    i = 0;
    while (i < params->nb_coders)
    {
        hub->coders[i].id = i + 1;
        hub->coders[i].n_compiles = 0;
        hub->coders[i].last_compile_start = 0;
        hub->coders[i].left_dongle_id = i;
        hub->coders[i].right_dongle_id = (i + 1) % params -> nb_coders;
        if (hub->coders[i].left_dongle_id < hub->coders[i].right_dongle_id)
        {
            hub->coders[i].first_dongle = hub->coders[i].left_dongle_id;
            hub->coders[i].second_dongle = hub->coders[i].right_dongle_id;
        }
        else
        {
           hub->coders[i].first_dongle = hub->coders[i].right_dongle_id;
           hub->coders[i].second_dongle = hub->coders[i].left_dongle_id;
        }
        hub->coders[i].hub = hub;
        if(pthread_mutex_init(&hub->coders[i].compile_mutex, NULL) != 0)
            return (1);
        hub->n_compile_initialised++;
        i++;
    }
    return (0);
}
static int  take_both(t_coder *coder, long first, long second)
{
    t_dongle    *dongles;

    dongles = coder->hub->dongles;
    if (take_dongle(coder, &dongles[first]) != 0)
        return (1);
    if (take_dongle(coder, &dongles[second]) != 0)
    {
        release_dongle(coder->hub, &dongles[first]);
        return (1);
    }
    return (0);
}
static void release_both(t_coder *coder, long first, long second)
{
    release_dongle(coder->hub, &coder->hub->dongles[second]);
    release_dongle(coder->hub, &coder->hub->dongles[first]);
}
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
    while (!should_stop(coder->hub))
    {
        if (take_both(coder, coder->first_dongle, coder->second_dongle) != 0)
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

