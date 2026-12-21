/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reverse_rotate.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 17:40:05 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/21 19:16:58 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static int	reverse_rotate(t_stack **stacks)
{
	t_stack	*new_last;
	t_stack	*last;

	if (!stacks || !*stacks || (*stacks)->next == NULL)
		return (0);
	last = *stacks;
	while (last->next != NULL)
		last = last->next;
	new_last = last->prev;
	new_last->next = NULL;
	(*stacks)->prev = last;
	last->next = *stacks;
	last->prev = NULL;
	*stacks = last;
	return (1);
}

static int	reverse_rotate_both(t_container *stacks)
{
	int	a;
	int	b;

	a = reverse_rotate(&stacks->a);
	b = reverse_rotate(&stacks->b);
	if (!a && !b)
		return (0);
	stacks->operation.rrr++;
	write(1, "rrr\n", 4);
	return (1);
}

int	reverse_rotate_operation(t_container *stacks, char *op)
{
	if (!stacks || !op)
		return (0);
	if (ft_strncmp(op, "rra", 4) == 0)
	{
		if (reverse_rotate(&stacks->a))
		{
			stacks->operation.rra++;
			write(1, "rra\n", 4);
			return (1);
		}
	}
	if (ft_strncmp(op, "rrb", 4) == 0)
	{
		if (reverse_rotate(&stacks->b))
		{
			stacks->operation.rrb++;
			write(1, "rrb\n", 4);
			return (1);
		}
	}
	if (ft_strncmp(op, "rrr", 4) == 0)
		return (reverse_rotate_both(stacks));
	return (0);
}
