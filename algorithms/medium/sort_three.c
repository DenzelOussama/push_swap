/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_three.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/25 10:46:46 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/31 00:43:22 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../push_swap.h"

static int	cases(t_container *t, int first, int second, int third)
{
	if (first < second && second < third)
		return (1);
	else if (first < second && second > third && first < third)
	{
		if (!swap_operation(t, "sa"))
			return (0);
		return (rotate_operation(t, "ra"));
	}
	else if (first > second && second < third && first < third)
		return (swap_operation(t, "sa"));
	else if (first < second && second > third && first > third)
		return (reverse_rotate_operation(t, "rra"));
	else if (first > second && second < third && first > third)
		return (rotate_operation(t, "ra"));
	else if (first > second && second > third)
	{
		if (!swap_operation(t, "sa"))
			return (0);
		return (reverse_rotate_operation(t, "rra"));
	}
	return (0);
}

int	sort_three(t_container *c)
{
	int	first;
	int	second;
	int	third;

	if (!c || !c->a)
		return (0);
	if (ft_lstsize(c->a) != 3)
		return (0);
	assign_rank(c->a);
	first = c->a->position;
	second = c->a->next->position;
	third = c->a->next->next->position;
	if (!cases(c, first, second, third))
		return (0);
	return (1);
}
