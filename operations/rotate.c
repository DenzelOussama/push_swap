/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 17:36:59 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/15 17:39:05 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "operations.h"

static int	rotate(t_stack **stacks)
{
	if (!stacks || !*stacks || (*stacks)->next == *stacks)
		return (0);
	*stacks = (*stacks)->next;
	return (1);
}

static int	rotate_both(t_container *stacks)
{
	int	a;
	int	b;

	a = rotate(&stacks->a);
	b = rotate(&stacks->b);
	if (!a && !b)
		return (stacks->operation.rr);
	stacks->operation.rr++;
	write(1, "rr\n", 3);
	return (stacks->operation.rr);
}

int	rotate_operation(t_container *stacks, char *op)
{
	if (!stacks || !op)
		return (0);
	if (ft_strncmp(op, "ra", 3) == 0)
	{
		if (rotate(&stacks->a) == 1)
		{
			stacks->operation.ra++;
			write(1, "ra\n", 3);
		}
		return (stacks->operation.ra);
	}
	if (ft_strncmp(op, "rb", 3) == 0)
	{
		if (rotate(&stacks->b) == 1)
		{
			stacks->operation.rb++;
			write(1, "rb\n", 3);
		}
		return (stacks->operation.rb);
	}
	if (ft_strncmp(op, "rr", 3) == 0)
		return (rotate_both(stacks));
	return (0);
}
