/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 17:26:00 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/22 17:01:26 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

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
	ft_lstadd_front(s, save);
	insert_head(d, save);
	return (1);
}

int	push_operation(t_container *stacks, char *op)
{
	if (!stacks || !op)
		return (0);
	if (ft_strncmp(op, "pa", 3) == 0)
	{
		if (push(&stacks->b, &stacks->a) == 1)
		{
			stacks->operation.pa++;
			write(1, "pa\n", 3);
			return (1);
		}
	}
	else if (ft_strncmp(op, "pb", 3) == 0)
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
