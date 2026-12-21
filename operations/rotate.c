/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 17:36:59 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/21 19:04:27 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static int	rotate(t_stack **stacks)
{
	t_stack	*first;
	t_stack	*last;

	if (!stacks || !*stacks || (*stacks)->next == NULL)
		return (0);
	first = *stacks;
	last = *stacks;
	while (last->next != NULL)
		last = last->next;
	*stacks = first->next;
	(*stacks)->prev = NULL;
	last->next = first;
	first->prev = last;
	first->next = NULL;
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
	if (ft_strncmp(op, "ra", 3) == 0)
	{
		if (rotate(&stacks->a))
		{
			stacks->operation.ra++;
			write(1, "ra\n", 3);
			return (1);
		}
	}
	else if (ft_strncmp(op, "rb", 3) == 0)
	{
		if (rotate(&stacks->b))
		{
			stacks->operation.rb++;
			write(1, "rb\n", 3);
			return (1);
		}
	}
	else if (ft_strncmp(op, "rr", 3) == 0)
		return (rotate_both(stacks));
	return (0);
}
