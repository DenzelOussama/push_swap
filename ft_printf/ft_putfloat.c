/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putfloat.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 17:04:00 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/26 17:49:27 by kbaaalla         ###   ########.fr       */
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

	counter = 0;
	integer = (int)n;
	decimal = n - integer;
	if (decimal < 0)
		decimal = -decimal;
	res = ft_putnbr(integer, fd);
	if (res == -1)
		return (-1);
	counter += res;
	if (write(fd, ".", 1) != 1)
		return (-1);
	counter++;
	fr = (int)(decimal * 100);
	res = put_fraction(fr, fd);
	if (res == -1)
		return (-1);
	counter += res;
	return (counter);
}
