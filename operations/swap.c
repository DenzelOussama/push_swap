/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 17:20:46 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/21 18:50:54 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static int	swap(t_stack *x)
{
	int	tmp;

	if (!x || x->next == NULL)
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
		return (0);
	stacks->operation.ss++;
	write(1, "ss\n", 3);
	return (1);
}

int	swap_operation(t_container *stacks, char *op)
{
	if (!stacks || !op)
		return (0);
	if (ft_strncmp(op, "sa", 3) == 0)
	{
		if (swap(stacks->a))
		{
			stacks->operation.sa++;
			write(1, "sa\n", 3);
			return (1);
		}
	}
	else if (ft_strncmp(op, "sb", 3) == 0)
	{
		if (swap(stacks->b))
		{
			stacks->operation.sb++;
			write(1, "sb\n", 3);
			return (1);
		}
	}
	else if (ft_strncmp(op, "ss", 3) == 0)
		return (swap_both(stacks));
	return (0);
}
