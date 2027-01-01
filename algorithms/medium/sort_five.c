/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_five.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/25 15:13:52 by kbaaalla          #+#    #+#             */
/*   Updated: 2027/01/01 17:37:32 by kbaaalla         ###   ########.fr       */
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

static int	execute_rotations(t_container *t, int rotations, char *op)
{
	while (rotations > 0)
	{
		if (op[1] == 'r')
		{
			if (!reverse_rotate_operation(t, op))
				return (0);
		}
		else if (!rotate_operation(t, op))
			return (0);
		rotations--;
	}
	return (1);
}

static int	to_top_helper(t_container *t, int index)
{
	int		size;
	int		rotations;
	char	*op;

	if (!t || !t->a || index < 0)
		return (0);
	size = ft_lstsize(t->a);
	if (index >= size)
		return (0);
	rotations = index;
	op = "ra";
	if (index > size / 2)
	{
		rotations = size - index;
		op = "rra";
	}
	return (execute_rotations(t, rotations, op));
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

int	sort_five(t_container *c)
{
	if (!c || !c->a || ft_lstsize(c->a) != 5 || c->b)
		return (0);
	assign_rank(c->a);
	if (!bring_rank_to_top(c, 0))
		return (0);
	if (!push_operation(c, "pb"))
		return (0);
	if (!bring_rank_to_top(c, 1))
		return (0);
	if (!push_operation(c, "pb"))
		return (0);
	if (!sort_three(c))
		return (0);
	if (!push_operation(c, "pa"))
		return (0);
	if (!push_operation(c, "pa"))
		return (0);
	return (1);
}
