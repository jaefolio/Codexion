/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_coders.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jifoo <jifoo@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 06:47:06 by jifoo             #+#    #+#             */
/*   Updated: 2026/12/24 06:47:06 by jifoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
** set_dongle_order: first_dongle = lower index, second = higher index.
** Every coder locks dongle mutexes in this global order, so two
** neighbours can never each hold one mutex and wait for the other.
*/
static void	set_dongle_order(t_coder *coder)
{
	if (coder->left_dongle_id < coder->right_dongle_id)
	{
		coder->first_dongle = coder->left_dongle_id;
		coder->second_dongle = coder->right_dongle_id;
	}
	else
	{
		coder->first_dongle = coder->right_dongle_id;
		coder->second_dongle = coder->left_dongle_id;
	}
}

/*
** Original init_coders (before the Norm refactor), kept for reference:
**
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
*/

/*
** init_coders: gives coder i its id (1..N), its left dongle (i) and
** right dongle ((i + 1) % N), its lock order, a pointer back to the hub,
** and its compile_mutex (counted for cleanup).
** Returns 1 if a mutex cannot be created.
*/
int	init_coders(t_hub *hub, t_params *params)
{
	long	i;

	i = 0;
	while (i < params->nb_coders)
	{
		hub->coders[i].id = i + 1;
		hub->coders[i].n_compiles = 0;
		hub->coders[i].last_compile_start = 0;
		hub->coders[i].left_dongle_id = i;
		hub->coders[i].right_dongle_id = (i + 1) % params->nb_coders;
		set_dongle_order(&hub->coders[i]);
		hub->coders[i].hub = hub;
		if (pthread_mutex_init(&hub->coders[i].compile_mutex, NULL) != 0)
			return (1);
		hub->n_compile_initialised++;
		i++;
	}
	return (0);
}
