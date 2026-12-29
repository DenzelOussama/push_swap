/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 13:02:53 by olgarh            #+#    #+#             */
/*   Updated: 2026/12/29 20:35:17 by kbaaalla         ###   ########.fr       */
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

void	ft_spit_stack(t_container *p, t_hold_list *output)
{
	t_stack		*a;
	t_stack		*temp;
	int			i;
	static int	count;
	int			size;

	// t_stack		**a_holder;
	i = 0;
	size = output->size;
	a = p->a;
	// printf("stack a before eneting:\n");
	// ft_ptstk(a);
	// a_holder = &(p->a);
	while (size)
	{
		// printf("\n%d\n", i++);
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
	// printf("stack b after eneting:\n");
	// ft_ptstk(p->b);
	while (p->b)
		push_operation(p, "pa");
	count++;
}

void	complex_algo(t_container **p, t_hold_list **list)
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
}
