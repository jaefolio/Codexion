/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: calebfoo <calebfoo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 17:11:10 by jifoo             #+#    #+#             */
/*   Updated: 2026/12/20 18:39:31 by calebfoo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
** validate_input: rejects bad arguments.
** Every value must be > 0, except dongle_cooldown which may be 0.
** The scheduler must be exactly "fifo" or "edf".
** Prints the error and returns 1 if something is invalid, else 0.
*/
int	validate_input(t_params *params)
{
	if (params->nb_coders <= 0)
		return (raise_error("Invalid coders value"));
	if (params->time_to_burnout <= 0)
		return (raise_error("Invalid time to burnout value"));
	if (params->time_to_compile <= 0)
		return (raise_error("Invalid time to compile value"));
	if (params->time_to_debug <= 0)
		return (raise_error("Invalid time to debug value"));
	if (params->time_to_refactor <= 0)
		return (raise_error("Invalid time to refactor value"));
	if (params->nb_compiles_required <= 0)
		return (raise_error("Invalid number of compiles required value"));
	if (params->dongle_cooldown < 0)
		return (raise_error("Invalid dongle cooldown value"));
	if (strcmp("fifo", params->scheduler) != 0
		&& strcmp("edf", params->scheduler) != 0)
		return (raise_error("Invalid scheduler type"));
	return (0);
}

/*
** parse_input: turns argv into numbers (ft_atol) stored in params,
** validates them, then builds the hub with init_hub.
** Returns 0 if everything is ready, 1 on error.
*/
int	parse_input(t_hub *hub, t_params *params, char **args)
{
	params->nb_coders = ft_atol(args[0]);
	params->time_to_burnout = ft_atol(args[1]);
	params->time_to_compile = ft_atol(args[2]);
	params->time_to_debug = ft_atol(args[3]);
	params->time_to_refactor = ft_atol(args[4]);
	params->nb_compiles_required = ft_atol(args[5]);
	params->dongle_cooldown = ft_atol(args[6]);
	params->scheduler = args[7];
	if (!validate_input(params))
		return (init_hub(hub, params));
	return (1);
}
