/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jifoo <jifoo@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 17:13:54 by jifoo             #+#    #+#             */
/*   Updated: 2026/11/29 22:58:34 by jifoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
** main: entry point.
** Checks there are exactly 8 arguments, parses and initialises the hub,
** runs the whole simulation, then frees everything.
** Returns 0 on success, 1 on any error.
*/
int	main(int argc, char **argv)
{
	t_params	params;
	t_hub		hub;

	if (argc != 9)
		return (raise_error("Invalid number of arguments!"));
	if (parse_input(&hub, &params, argv + 1))
		return (1);
	if (init_thread(&hub))
	{
		cleanup_hub(&hub, &params);
		return (1);
	}
	cleanup_hub(&hub, &params);
	return (0);
}
