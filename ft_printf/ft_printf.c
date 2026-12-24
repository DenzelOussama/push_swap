/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 00:38:56 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/24 13:35:14 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	checker(int fd, va_list ap, const char s)
{
	int	counter;

	counter = 0;
	if (s == 'd')
		counter += ft_putnbr(va_arg(ap, int));
	else if (s == 's')
		counter += ft_putstr(va_arg(ap, char *));
	else if (s == '%')
		counter += ft_putchar(s);
	else
		counter += ft_putchar(s);
	if (counter < 0)
		return (-1);
	return (counter);
}

int	ft_printf(int fd, const char *format, ...)
{
	va_list	arg;
	int		index;
	int		counter;

	counter = 0;
	index = -1;
	if (write(1, "", 0) == -1 || format == NULL)
		return (-1);
	va_start(arg, format);
	while (format[++index])
	{
		if (format[index] != '%')
			counter += ft_putchar(format[index]);
		else if (format[index] == '%' && format[index + 1])
			counter += checker( arg, format[index++ + 1]);
		else if (format[index] == '%' && format[index + 1] == '\0')
			return (va_end(arg), -1);
	}
	return (va_end(arg), counter);
}
