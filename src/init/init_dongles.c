/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_dongles.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jifoo <jifoo@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 06:47:06 by jifoo             #+#    #+#             */
/*   Updated: 2026/12/24 06:47:06 by jifoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	init_dongles(t_hub *hub, t_params *params)
{
	long	i;

	i = 0;
	while (i < params->nb_coders)
	{
		hub->dongles[i].id = i + 1;
		hub->dongles[i].available_at = 0;
		hub->dongles[i].held = 0;
		if (heap_init(&hub->dongles[i].queue, 2) != 0)
			return (1);
		if (pthread_mutex_init(&hub->dongles[i].mutex, NULL) != 0)
			return (1);
		hub->n_mutex_initialised++;
		if (pthread_cond_init(&hub->dongles[i].cond, NULL) != 0)
			return (1);
		hub->n_cond_initialised++;
		i++;
	}
	return (0);
}
