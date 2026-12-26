/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_back.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 20:35:44 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/25 22:21:10 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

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
			max = current->position;
		current = current->next;
	}
	return (max);
}

static int	find_position_index(t_stack *b, int max)
{
	t_stack	*current;
	int		index;

	if (!b)
		return (-1);
	current = b;
	index = 0;
	while (current)
	{
		if (current->position == max)
			return (index);
		current = current->next;
		index++;
	}
	return (-1);
}

static int	move_max(t_container *p, int index, int size)
{
	if (index == 0)
		return (push_operation(p, "pa"));
	if (index < size / 2)
		return (rotate_operation(p, "rb"));
	return (reverse_rotate_operation(p, "rrb"));
}

static int	ops(t_container *p)
{
	int	max;
	int	index;
	int	size;

	max = find_max_position(p->b);
	if (max == -1)
		return (-1);
	index = find_position_index(p->b, max);
	if (index == -1)
		return (-1);
	size = ft_lstsize(p->b);
	return (move_max(p, index, size));
}

int	sort_back(t_container *p)
{
	if (!p)
		return (-1);
	while (p->b)
	{
		if (ops(p) != 1)
			return (-1);
	}
	return (0);
}
