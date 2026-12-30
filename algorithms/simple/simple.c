/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olgarh <olgarh@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 21:11:47 by olgarh            #+#    #+#             */
/*   Updated: 2026/12/30 11:40:01 by olgarh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../push_swap.h"

static t_stack	*ft_find_min(t_stack *a)
{
	t_stack	*min;

	min = a;
	while (a)
	{
		if (a->n < min->n)
			min = a;
		a = a->next;
	}
	return (min);
}

static void	ft_to_front(t_container *p, int index, int size)
{
	if (index <= size / 2)
	{
		while (index > 0 && !ft_checkifsorted(p->a))
		{
			rotate_operation(p, "ra");
			index--;
		}
	}
	else
	{
		while (index < size && !ft_checkifsorted(p->a))
		{
			reverse_rotate_operation(p, "rra");
			index++;
		}
	}
}

void	simple_algo(t_container *p)
{
	int		size;
	t_stack	*min;

	size = p->size;
	while (!ft_checkifsorted(p->a))
	{
		ft_change_position(p->a);
		min = ft_find_min(p->a);
		ft_to_front(p, min->position, size);
		if (!ft_checkifsorted(p->a))
		{
			push_operation(p, "pb");
			size--;
		}
	}
	while (p->b)
		push_operation(p, "pa");
}
