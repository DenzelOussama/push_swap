/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_five.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/25 15:13:52 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/25 15:32:58 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../push_swap.h"

static int	find_rank_index(t_container *t, int rank)
{
	int		index;
	t_stack	*current;

	if (!t || !t->a)
		return (-1);
	current = t->a;
	index = 0;
	while (current)
	{
		if (current->position == rank)
			return (index);
		current = current->next;
		index++;
	}
	return (-1);
}

static int	to_top_helper(t_container *t, int index)
{
	int	rotations;
	int	size;

	size = ft_lstsize(t->a);
	if (index <= size / 2)
	{
		rotations = index;
		while (rotations > 0)
		{
			if (!rotate_operation(t, "ra"))
				return (0);
			rotations--;
		}
	}
	else if (index > size / 2)
	{
		rotations = size - index;
		while (rotations > 0)
		{
			if (!reverse_rotate_operation(t, "rra"))
				return (0);
			rotations--;
		}
	}
	return (1);
}

static int	bring_rank_to_top(t_container *t, int rank)
{
	int	index;

	if (!t || !t->a)
		return (0);
	index = find_rank_index(t, rank);
	if (index == -1)
		return (0);
	return (to_top_helper(t, index));
}

int	sort_five(t_container *t)
{
	if (!t || ft_lstsize(t->a) != 5 || t->b)
		return (0);
	if (!bring_rank_to_top(t, 0))
		return (0);
	if (!push_operation(t, "pb"))
		return (0);
	if (!bring_rank_to_top(t, 1))
		return (0);
	if (!push_operation(t, "pb"))
		return (0);
	if (!sort_three(t))
		return (0);
	if (!push_operation(t, "pa"))
		return (0);
	if (!push_operation(t, "pa"))
		return (0);
	return (1);
}
