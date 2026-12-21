/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   log.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: calebfoo <calebfoo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 17:20:59 by jifoo             #+#    #+#             */
/*   Updated: 2026/12/21 15:56:09 by calebfoo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int log_status(t_coder *coder, const char *msg)
{
    long now;
    long elapsed;
    
    pthread_mutex_lock(&coder->hub->log_mutex);
    now = now_ms();
    if (now == -1)
    {
        pthread_mutex_unlock(&coder->hub->log_mutex);
        return (1);
    }
    elapsed = now - coder->hub->start_time;
    if (!should_stop(coder->hub))
        printf("%ld %ld %s\n",elapsed, coder->id, msg);
    pthread_mutex_unlock(&coder->hub->log_mutex);
    return (0);
}