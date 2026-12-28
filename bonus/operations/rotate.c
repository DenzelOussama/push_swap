/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 17:36:59 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/28 10:52:46 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap_bonus.h"

static int	rotate(t_stack **stacks)
{
	t_stack	*first;

	if (!stacks || !*stacks || (*stacks)->next == NULL)
		return (0);
	first = *stacks;
	*stacks = first->next;
	(*stacks)->prev = NULL;
	first->next = NULL;
	first->prev = NULL;
	ft_lstadd_back(stacks, first);
	return (1);
}

static int	rotate_both(t_container *stacks)
{
	int	a;
	int	b;

	a = rotate(&stacks->a);
	b = rotate(&stacks->b);
	if (!a && !b)
		return (0);
	stacks->operation.rr++;
	write(1, "rr\n", 3);
	return (1);
}

int	rotate_operation(t_container *stacks, char *op)
{
	if (!stacks || !op)
		return (0);
	if (ft_strcmp(op, "ra") == 0)
	{
		if (rotate(&stacks->a))
		{
			stacks->operation.ra++;
			write(1, "ra\n", 3);
			return (1);
		}
	}
	else if (ft_strcmp(op, "rb") == 0)
	{
		if (rotate(&stacks->b))
		{
			stacks->operation.rb++;
			write(1, "rb\n", 3);
			return (1);
		}
	}
	else if (ft_strcmp(op, "rr") == 0)
		return (rotate_both(stacks));
	return (0);
}
