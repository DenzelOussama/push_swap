/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 00:40:17 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/24 15:02:44 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	put_sign(long *n, int fd)
{
	if (*n >= 0)
		return (0);
	else
	{
		if (write(fd, "-", 1) == 1)
			*n = -(*n);
		else
			return (-1);
	}
	return (1);
}

int	ft_putnbr(int nb, int fd)
{
	long	n;
	char	c;
	int		counter;
	int		res;

	counter = 0;
	n = nb;
	res = put_sign(&n, fd);
	if (res == -1)
		return (-1);
	counter += res;
	if (n >= 10)
	{
		res = ft_putnbr(n / 10, fd);
		if (res == -1)
			return (-1);
		counter += res;
	}
	c = n % 10 + '0';
	if (write(fd, &c, 1) != 1)
		return (-1);
	counter++;
	return (counter);
}
