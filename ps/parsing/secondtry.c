/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   secondtry.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 03:14:48 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/11 03:14:49 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libpushswap.h"

int	main(int argc, char **argv)
{
	char	**result;
	int		i;

	if (argc == 1)
	{
		printf("ERROR:add arguments\n");
		return (0);
	}
	i = 0;
	argv += 1;
	result = ft_split(*argv, ' ');
	while (result[i])
	{
		printf("%s", result[i]);
		i++;
	}
	return (0);
}
