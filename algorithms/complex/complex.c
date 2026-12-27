/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olgarh <olgarh@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 13:02:53 by olgarh            #+#    #+#             */
/*   Updated: 2026/12/27 21:06:06 by olgarh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../push_swap.h"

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

void	ft_ptstk(t_stack *a)
{
	while (a)
	{
		printf("%d ", a->n);
		a = a->next;
		if (a)
			printf("-> ");
	}
	printf("\n\n");
}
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
	assign_rank((*p)->a);
	while ((*list)->size)
	{
		ft_spit_stack(*p, *list);
		if (ft_checkifsorted((*p)->a))
			break ;
		(*list)->size--;
	}
	ft_ptstk((*p)->a);
}