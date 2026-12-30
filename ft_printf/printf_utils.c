/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putstr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 00:40:01 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/30 00:28:18 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putstr(char *str, int fd)
{
	int	i;

	i = 0;
	if (!str)
	{
		if (write(fd, "(null)", 6) != 6)
			return (-1);
		return (6);
	}
	while (str[i] != '\0')
	{
		if (write(fd, &str[i], 1) != 1)
			return (-1);
		i++;
	}
	return (i);
}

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
