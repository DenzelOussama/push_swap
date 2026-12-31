/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olgarh <olgarh@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 13:02:53 by olgarh            #+#    #+#             */
/*   Updated: 2026/12/31 00:12:44 by olgarh           ###   ########.fr       */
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

static void	ft_spit_stack(t_container *p)
{
	t_stack		*a;
	t_stack		*temp;
	static int	count;
	int			size;

	size = p->size;
	a = p->a;
	while (size)
	{
		temp = a->next;
		if ((p->a->position >> count) & 1)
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

void	complex_algo(t_container *p)
{
	int	amount;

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
	amount = ft_bit_counter(p->size);
	assign_rank(p->a);
	while (amount)
	{
		ft_spit_stack(p);
		if (ft_checkifsorted(p->a))
			break ;
		amount--;
	}
}
