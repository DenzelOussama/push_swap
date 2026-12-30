/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 00:38:56 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/29 23:53:42 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	checker(int fd, va_list *ap, const char s)
{
	int	counter;

	counter = 0;
	if (s == 'd')
		counter += ft_putnbr(va_arg(*ap, int), fd);
	else if (s == 's')
		counter += ft_putstr(va_arg(*ap, char *), fd);
	else if (s == 'f')
		counter += ft_putfloat(va_arg(*ap, double), fd);
	else
	{
		if (write(fd, &s, 1) != 1)
			return (-1);
		counter = 1;
	}
	if (counter < 0)
		return (-1);
	return (counter);
}

static int	help(const char *format, va_list *arg, int fd)
{
	int	index;
	int	counter;
	int	res;

	index = -1;
	counter = 0;
	while (format[++index])
	{
		if (format[index] != '%')
		{
			if (write(fd, &format[index], 1) != 1)
				return (-1);
			counter++;
		}
		else if (format[index + 1])
		{
			res = checker(fd, arg, format[++index]);
			if (res < 0)
				return (-1);
			counter += res;
		}
		else
			return (-1);
	}
	return (counter);
}

int	ft_printf(int fd, const char *format, ...)
{
	va_list	arg;
	int		counter;

	if (write(fd, "", 0) == -1 || !format)
		return (-1);
	va_start(arg, format);
	counter = help(format, &arg, fd);
	va_end(arg);
	return (counter);
}
