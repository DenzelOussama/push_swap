/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olgarh <olgarh@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 13:02:53 by olgarh            #+#    #+#             */
/*   Updated: 2026/12/30 11:37:41 by olgarh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../push_swap.h"

void	ft_print_rank(t_stack *s)
{
	while (s)
	{
		printf("%d ", s->position);
		s = s->next;
	}
}

static void	ft_spit_stack(t_container *p, t_hold_list *output)
{
	t_stack		*a;
	t_stack		*temp;
	static int	count;
	int			size;

	size = output->size;
	a = p->a;

	while (size)
	{
		temp = a->next;
		if ((a->position >> count) & 1)
			rotate_operation(p, "ra");
		else
			push_operation(p, "pb");
		if (!temp)
			break ;
		a = temp;
		size--;
	}
	while (p->b)
		push_operation(p, "pa");
	count++;
}

t_stack	*complex_algo(t_container **p, t_hold_list **list)
{
	int amount = (*list)->size;
	assign_rank((*p)->a);
	while (amount)
	{
		ft_spit_stack(*p, *list);
		if (ft_checkifsorted((*p)->a))
			break ;
		amount--;
	}
	return ((*p)->a);
}
