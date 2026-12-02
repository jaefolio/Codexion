/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coders.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jifoo <jifoo@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 22:49:59 by jifoo             #+#    #+#             */
/*   Updated: 2026/12/02 17:34:21 by jifoo            ###   ########.fr       */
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
        hub->coders[i].hub = hub;
        printf("coder id: %ld\n", hub->coders[i].id);
        printf("n compiles: %ld\n", hub->coders[i].n_compiles);
        printf("last compile start: %ld\n", hub->coders[i].last_compile_start);
        printf("left dongle id: %ld\n", hub->coders[i].left_dongle_id);
        printf("right dongle id: %ld\n", hub->coders[i].right_dongle_id);
        i++;
    }
    return (0);
}
void    *coder_routine(void *arg)
{
    t_coder *coder;
    
    coder = (t_coder *)arg;
    if (log_status(coder, "started") != 0)
        return (NULL);
    return (NULL);
}
