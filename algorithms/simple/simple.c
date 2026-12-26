/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olgarh <olgarh@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 21:11:47 by olgarh            #+#    #+#             */
/*   Updated: 2026/12/26 12:28:37 by olgarh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../push_swap.h"

static t_stack	*ft_find_min(t_stack *a)
{
	int		min;
	t_stack	*output;

	min = 2147483647;
	output = NULL;
	while (a)
	{
		if (a->n <= min)
		{
			output = a;
			min = a->n;
		}
		a = a->next;
	}
	return (output);
}
static int	ft_checkifsorted(t_stack *a)
{
	while (a->next)
	{
		if (a->n > a->next->n)
			return (0);
		a = a->next;
	}
	return (1);
}

void	simple_algo(t_hold_list **result, t_container **p)
{
	int		many_indexes;
	t_stack	*min_ptr;

	(*p)->a = (*result)->start;
	(*p)->b = NULL;
	many_indexes = (*result)->size;
	if (ft_checkifsorted((*p)->a))
		return ;
	while (many_indexes)
	{
		min_ptr = ft_find_min((*p)->a);
		if (many_indexes > 1)
			while (min_ptr->position != 0)
			{
				if (min_ptr->position >= many_indexes / 2)
				{
					reverse_rotate_operation(*p, "rra");
					min_ptr->position = (min_ptr->position + 1) % many_indexes;
					ft_change_position((*p)->a);
				}
				else
				{
					rotate_operation(*p, "ra");
					min_ptr->position = (min_ptr->position - 1) % many_indexes;
					ft_change_position((*p)->a);
				}
				if (ft_checkifsorted((*p)->a))
					break ;
			}
		push_operation(*p, "pb");
		if (ft_checkifsorted((*p)->a))
			break ;
		many_indexes--;
	}
	while ((*result)->size)
	{
		push_operation(*p, "pa");
		(*result)->size -= 1;
	}
}
