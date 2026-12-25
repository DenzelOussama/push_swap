/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   edgecases.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/25 10:46:46 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/25 13:28:11 by kbaaalla         ###   ########.fr       */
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

int	sort_three(t_container *t)
{
	int	first;
	int	second;
	int	third;

	if (!t || ft_lstsize(t->a) != 3)
		return (0);
	first = t->a->position;
	second = t->a->next->position;
	third = t->a->next->next->position;
	if (!cases(t, first, second, third))
		return (0);
	return (1);
}

static int find_rank_index(t_container *t , int rank)
{
    int index;
    t_stack *current;
    
    if(!t || !t->a)
        return(-1);
    current = t->a;
    index = 0;
    while(current)
    {
        if(current->position == rank)
            return(index);
        current = current->next;
        index++;
    }    
    return(-1);
}

static int bring_rank_to_top(t_container *t, int rank)
{
    int index;
    int size;
    
    if(!t || !t->a)
        return (-1);
}

int	sort_five(t_container *t)
{
    if(!t || ft_lstsize(t->a) != 5)
        return(0);
}
