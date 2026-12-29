/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jifoo <jifoo@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 17:13:06 by jifoo             #+#    #+#             */
/*   Updated: 2026/12/29 15:20:19 by jifoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
** raise_error: prints "[ERROR] message" to stderr and returns 1.
*/
int	raise_error(char *str)
{
	fprintf(stderr, "[ERROR] %s\n", str);
	return (1);
}

/*
** is_num: returns value if every character of str is a digit,
** else -1. A sign or a space makes the whole input invalid.
*/
static long	is_num(long value, char *str)
{
	if (!*str)
		return (-1);
	while (*str)
	{
		if (!(*str >= '0' && *str <= '9'))
			return (-1);
		str++;
	}
	return (value);
}

/*
** ft_atol: converts str to a long. Returns -1 on overflow, and -1
** (through is_num) if str contains anything other than digits.
*/
long	ft_atol(char *str)
{
	int		i;
	int		sign;
	long	res;

	i = 0;
	sign = 1;
	res = 0;
	while (str[i] == ' ' || (str[i] >= 9 && str[i] <= 13))
		i++;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			sign *= -1;
		i++;
	}
	while (str[i] >= '0' && str[i] <= '9')
	{
		if (res > (LONG_MAX - (str[i] - '0')) / 10)
			return (-1);
		res = res * 10 + (str[i] - '0');
		i++;
	}
	return (is_num(res * sign, str));
}
