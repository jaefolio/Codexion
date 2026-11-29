/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongles.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jifoo <jifoo@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 22:49:48 by jifoo             #+#    #+#             */
/*   Updated: 2026/11/29 22:50:43 by jifoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int init_dongles(t_hub *hub, t_params *params)
{
    long i;

    i = 0;
    while (i < params->nb_coders)
    {
        hub->dongles[i].id = i + 1;
        if(pthread_mutex_init(&hub->dongles[i].mutex, NULL) != 0)
            return (1);
        hub->n_mutex_initialised++;
        printf("dongle id: %ld\n", hub->dongles[i].id);
        printf("n_mutex_init: %ld\n", hub->n_mutex_initialised);
        i++;
    }
    return (0);
}