/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reverse_rotate.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 17:40:05 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/15 17:46:42 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "operations.h"

static int	reverse_rotate(t_stack **stacks)
{
	if (!stacks || !*stacks || (*stacks)->prev == *stacks)
		return (0);
	*stacks = (*stacks)->prev;
	return (1);
}

static int	reverse_rotate_both(t_container *stacks)
{
	int	a;
	int	b;

	a = reverse_rotate(&stacks->a);
	b = reverse_rotate(&stacks->b);
	if (!a && !b)
		return (stacks->operation.rrr);
	stacks->operation.rrr++;
	write(1, "rrr\n", 4);
	return (stacks->operation.rrr);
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
		}
		return (stacks->operation.rra);
	}
	if (ft_strncmp(op, "rrb", 4) == 0)
	{
		if (reverse_rotate(&stacks->b))
		{
			stacks->operation.rrb++;
			write(1, "rrb\n", 4);
		}
		return (stacks->operation.rrb);
	}
	if (ft_strncmp(op, "rrr", 4) == 0)
		return (reverse_rotate_both(stacks));
	return (0);
}
