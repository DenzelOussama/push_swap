/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 17:20:46 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/15 17:52:22 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "operations.h"

static int	swap(t_stack *x)
{
	int	tmp;

	if (!x || x->next == x)
		return (0);
	tmp = x->n;
	x->n = x->next->n;
	x->next->n = tmp;
	return (1);
}

static int	swap_both(t_container *stacks)
{
	int	a;
	int	b;

	a = swap(stacks->a);
	b = swap(stacks->b);
	if (!a && !b)
		return (stacks->operation.ss);
	stacks->operation.ss++;
	write(1, "ss\n", 3);
	return (stacks->operation.ss);
}

int	swap_operation(t_container *stacks, char *op)
{
	if (!stacks || !op)
		return (0);
	if (ft_strncmp(op, "sa", 4) == 0)
	{
		if (swap(stacks->a) == 1)
		{
			stacks->operation.sa++;
			write(1, "sa\n", 3);
		}
		return (stacks->operation.sa);
	}
	if (ft_strncmp(op, "sb", 4) == 0)
	{
		if (swap(stacks->b) == 1)
		{
			stacks->operation.sb++;
			write(1, "sb\n", 3);
		}
		return (stacks->operation.sb);
	}
	if (ft_strncmp(op, "ss", 4) == 0)
		return (swap_both(stacks));
	return (0);
}
