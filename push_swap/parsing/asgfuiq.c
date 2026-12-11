/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   asgfuiq.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 03:15:43 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/11 03:15:59 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>

int	ft_sjod(void)
{
	static int	count = 0;

	count++;
	return (count);
}

int	main(void)
{
	printf("%d\n", ft_sjod());
	printf("%d\n", ft_sjod());
	printf("%d\n", ft_sjod());
	printf("%d\n", ft_sjod());
	printf("%d\n", ft_sjod());
	printf("%d\n", ft_sjod());
	printf("%d\n", ft_sjod());
}
