/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olgarh <olgarh@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 13:02:53 by olgarh            #+#    #+#             */
/*   Updated: 2027/01/02 12:04:13 by olgarh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../push_swap.h"

int	ft_bit_counter(int size)
{
	int	result;

	result = 0;
	while (size)
	{
		result++;
		size /= 2;
	}
	return (result);
}

static int	ft_stack_len(t_stack *s)
{
	int	len;

	len = 0;
	while (s)
	{
		len++;
		s = s->next;
	}
	return (len);
}

static void	ft_split_back(t_container *t, int bit)
{
	int	len;

	len = ft_stack_len(t->b);
	while (len--)
	{
		if ((t->b->position >> bit) & 1)
			push_operation(t, "pa");
		else
			rotate_operation(t, "rb");
	}
}

static void	ft_split_stack(t_container *p, int bit, int bits)
{
	int	len;

	len = ft_stack_len(p->a);
	while (len--)
	{
		if ((p->a->position >> bit) & 1)
			rotate_operation(p, "ra");
		else
			push_operation(p, "pb");
	}
	if (bit + 1 < bits)
		ft_split_back(p, bit + 1);
	else
		while (p->b)
			push_operation(p, "pa");
}

void	complex_algo(t_container *p)
{
	int	bits;
	int	bit;

	if (p->size == 3)
	{
		sort_three(p);
		return ;
	}
	if (p->size == 5)
	{
		sort_five(p);
		return ;
	}
	bits = ft_bit_counter(p->size);
	bit = 0;
	assign_rank(p->a);
	while (bit < bits)
	{
		ft_split_stack(p, bit, bits);
		if (!p->b && ft_checkifsorted(p->a))
			break ;
		bit++;
	}
}
