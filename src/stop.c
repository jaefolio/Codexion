/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stop.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: calebfoo <calebfoo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 15:51:08 by calebfoo          #+#    #+#             */
/*   Updated: 2026/12/06 16:05:05 by calebfoo         ###   ########.fr       */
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
    pthread_mutex_unlock(&hub->state_mutex);
}