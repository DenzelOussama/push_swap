/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 10:08:10 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/25 22:21:14 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	ft_print_stack(t_stack *a,int size)
{
	while (size)
	{
		printf("%d ", a->n);
		a = a->next;
		if(a)
            printf("-> ");
        size--;
	}
}

int	ft_sqrt(int n)
{
	int	result;

	result = 0;
	while (result * result <= n)
		result++;
	return (result - 1);
}
