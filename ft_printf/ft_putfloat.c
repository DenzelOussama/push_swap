/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putfloat.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 17:04:00 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/30 00:03:56 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	put_fraction(int fr, int fd)
{
	int	count;
	int	digits;
	int	res;
	int	original;

	digits = 1;
	count = 0;
	original = fr;
	while (fr / 10)
	{
		digits++;
		fr /= 10;
	}
	while (count < 2 - digits)
	{
		if (write(fd, "0", 1) != 1)
			return (-1);
		count++;
	}
	res = ft_putnbr(original, fd);
	if (res == -1)
		return (-1);
	return (count + res);
}

int	ft_putfloat(double n, int fd)
{
	int		integer;
	double	decimal;
	int		counter;
	int		res;
	int		fr;

	integer = (int)n;
	decimal = n - integer;
	counter = (n < 0 && integer == 0);
	if (counter && write(fd, "-", 1) != 1)
		return (-1);
	if (decimal < 0)
		decimal = -decimal;
	res = ft_putnbr(integer, fd);
	if (res < 0)
		return (-1);
	counter += res;
	if (write(fd, ".", 1) != 1)
		return (-1);
	fr = (int)(decimal * 100);
	res = put_fraction(fr, fd);
	if (res < 0)
		return (-1);
	return (counter + 1 + res);
}
