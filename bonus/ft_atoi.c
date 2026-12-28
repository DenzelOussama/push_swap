/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 18:11:28 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/28 18:39:37 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap_bonus.h"

ssize_t	ft_atoi(const char *nptr)
{
	int		sign;
	ssize_t	result;

	result = 0;
	sign = 1;
	while ((*nptr >= 9 && *nptr <= 13) || *nptr == 32)
		nptr++;
	if (*nptr == '-' || *nptr == '+')
	{
		if (*nptr == '-')
			sign = -1;
		nptr++;
	}
	while (*nptr >= '0' && *nptr <= '9')
	{
		result = result * 10 + (*nptr - '0');
		if (sign == 1 && result > 2147483647)
			return (2147483649L);
		if (sign == -1 && result > 2147483648L)
			return (-2147483649L);
		nptr++;
	}
	return (result * sign);
}
