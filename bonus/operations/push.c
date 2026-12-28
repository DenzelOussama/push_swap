/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 17:26:00 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/28 10:52:40 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap_bonus.h"

static void	remove_head(t_stack **s, t_stack *save)
{
	if (save->next == NULL)
		*s = NULL;
	else
	{
		*s = save->next;
		(*s)->prev = NULL;
	}
}

static int	push(t_stack **s, t_stack **d)
{
	t_stack	*save;

	if (!s || !d || !*s)
		return (0);
	save = *s;
	remove_head(s, save);
	ft_lstadd_front(d, save);
	return (1);
}

int	push_operation(t_container *stacks, char *op)
{
	if (!stacks || !op)
		return (0);
	if (ft_strcmp(op, "pa") == 0)
	{
		if (push(&stacks->b, &stacks->a) == 1)
		{
			stacks->operation.pa++;
			write(1, "pa\n", 3);
			return (1);
		}
	}
	else if (ft_strcmp(op, "pb") == 0)
	{
		if (push(&stacks->a, &stacks->b) == 1)
		{
			stacks->operation.pb++;
			write(1, "pb\n", 3);
			return (1);
		}
	}
	return (0);
}
