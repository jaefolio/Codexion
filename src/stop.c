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

int should_stop(t_hub *hub)
{
    int stop;
    
    pthread_mutex_lock(&hub->state_mutex);
    stop = hub->stop_flag;
    pthread_mutex_unlock(&hub->state_mutex);
    return (stop);  
}

void    request_stop(t_hub *hub)
{
    pthread_mutex_lock(&hub->state_mutex);
    hub->stop_flag = 1;
    pthread_cond_broadcast(&hub->state_changed);
    pthread_mutex_unlock(&hub->state_mutex);
}