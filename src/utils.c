/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olgarh <olgarh@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 10:08:10 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/27 22:50:22 by olgarh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	ft_print_stack(t_stack *a)
{
	while (a)
	{
		printf("%d ", a->n);
		a = a->next;
		if (a)
			printf("-> ");
	}
	printf("\n");
}


int	ft_sqrt(int n)
{
	int	result;

	result = 0;
	while (result * result <= n)
		result++;
	return (result - 1);
}

int	ft_checkifsorted(t_stack *a)
{
	while (a->next)
	{
		if (a->n > a->next->n)
			return (0);
		a = a->next;
	}
	return (1);
}