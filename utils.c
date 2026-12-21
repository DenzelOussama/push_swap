/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 20:35:44 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/21 21:31:47 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	ft_sqrt(int n)
{
	int	result;

	result = 0;
	while (result * result <= n)
		result++;
	return (result - 1);
}

static int	find_max_position(t_stack *b)
{
	t_stack	*current;
	int		max;

	if (!b)
		return (-1);
	current = b;
	max = b->position;
	while (current)
	{
		if (current->position > max)
		{
			max = current->position;
		}
		current = current->next;
	}
	return (max);
}

static int	find_position_index(t_stack *b, int max)
{
    t_stack *current;
    int index;
}

int	sort_back(t_container *p)
{
}
