/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reverse_rotate.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 17:40:05 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/28 17:27:49 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap_bonus.h"

static int	reverse_rotate(t_stack **stacks)
{
	t_stack	*last;

	if (!stacks || !*stacks || (*stacks)->next == NULL)
		return (0);
	last = ft_lstlast(*stacks);
	last->prev->next = NULL;
	ft_lstadd_front(stacks, last);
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
	return (1);
}

int	reverse_rotate_operation(t_container *stacks, char *op)
{
	if (!stacks || !op)
		return (0);
	if (ft_strcmp(op, "rra") == 0)
	{
		if (reverse_rotate(&stacks->a))
		{
			stacks->operation.rra++;
			return (1);
		}
	}
	if (ft_strcmp(op, "rrb") == 0)
	{
		if (reverse_rotate(&stacks->b))
		{
			stacks->operation.rrb++;
			return (1);
		}
	}
	if (ft_strcmp(op, "rrr") == 0)
		return (reverse_rotate_both(stacks));
	return (0);
}
