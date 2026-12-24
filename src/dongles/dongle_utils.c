/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jifoo <jifoo@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 06:47:06 by jifoo             #+#    #+#             */
/*   Updated: 2026/12/24 06:47:06 by jifoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
** These four helpers were "static" in dongles.c. They are now shared
** (prototypes in codexion.h) because take_dongles.c uses them.
** Their bodies are unchanged.
*/
int	dongle_ready(t_dongle *dongle)
{
	return (dongle->held == 0 && now_ms() >= dongle->available_at);
}

long	take_ticket(t_hub *hub)
{
	long	ticket;

	pthread_mutex_lock(&hub->state_mutex);
	ticket = hub->next_ticket;
	hub->next_ticket++;
	pthread_mutex_unlock(&hub->state_mutex);
	return (ticket);
}

t_request	make_request(t_coder *coder)
{
	t_request	req;

	req.coder_id = coder->id;
	req.ticket = take_ticket(coder->hub);
	pthread_mutex_lock(&coder->compile_mutex);
	req.deadline = coder->last_compile_start
		+ coder->hub->params.time_to_burnout;
	pthread_mutex_unlock(&coder->compile_mutex);
	return (req);
}

int	my_turn(t_coder *coder, t_dongle *first, t_dongle *second)
{
	return (dongle_ready(first) && dongle_ready(second)
		&& heap_peek(&first->queue).coder_id == coder->id
		&& heap_peek(&second->queue).coder_id == coder->id);
}
