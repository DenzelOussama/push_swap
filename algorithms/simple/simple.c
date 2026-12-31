/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olgarh <olgarh@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 21:11:47 by olgarh            #+#    #+#             */
/*   Updated: 2026/12/31 00:12:21 by olgarh           ###   ########.fr       */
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

static void	ft_sortless(t_container *p)
{
	int	size;

	size = p->size;
	if (size == 3)
	{
		sort_three(p);
		return ;
	}
	if (size == 5)
	{
		sort_five(p);
		return ;
	}
}

void	simple_algo(t_container *p)
{
	int		size;
	t_stack	*min;

	size = p->size;
	if (size == 5 || size == 3)
	{
		ft_sortless(p);
		return ;
	}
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
