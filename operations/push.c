/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 17:26:00 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/15 17:31:08 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "operations.h"

static void	remove_head(t_stack **s, t_stack *save)
{
	if (save->next == save)
		*s = NULL;
	else
	{
		*s = save->next;
		(*s)->prev = save->prev;
		(save->prev)->next = *s;
	}
}

static void	insert_head(t_stack **d, t_stack *save)
{
	if (!*d)
	{
		save->next = save;
		save->prev = save;
		*d = save;
	}
	else
	{
		save->next = *d;
		save->prev = (*d)->prev;
		(*d)->prev->next = save;
		(*d)->prev = save;
		*d = save;
	}
}

static int	push(t_stack **s, t_stack **d)
{
	t_stack	*save;

	if (!s || !d || !*s)
		return (0);
	save = *s;
	remove_head(s, save);
	insert_head(d, save);
	return (1);
}

int	push_operation(t_container *stacks, char *op)
{
	if (!stacks || !op)
		return (0);
	if (ft_strncmp(op, "pa", 4) == 0)
	{
		if (push(&stacks->b, &stacks->a) == 1)
		{
			stacks->operation.pa++;
			write(1, "pa\n", 3);
		}
		return (stacks->operation.pa);
	}
	if (ft_strncmp(op, "pb", 4) == 0)
	{
		if (push(&stacks->a, &stacks->b) == 1)
		{
			stacks->operation.pb++;
			write(1, "pb\n", 3);
		}
		return (stacks->operation.pb);
	}
	return (0);
}
