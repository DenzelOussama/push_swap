/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   chunk.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 11:59:30 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/27 09:59:28 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../push_swap.h"

static int	push_chunk(t_container *t, int *size, int *checked)
{
	if (push_operation(t, "pb"))
	{
		(*size)--;
		(*checked)++;
	}
	else
		return (0);
	return (1);
}

static int	rotate_chunk(t_container *t, int *size, int *checked)
{
	if (*size > 1)
	{
		if (!rotate_operation(t, "ra"))
			return (0);
	}
	(*checked)++;
	return (1);
}

static int	process_chunk(t_container *t, int chunk, int *size, int *checked)
{
	if (!t || !t->a)
		return (0);
	if (t->a->position <= chunk)
		return (push_chunk(t, size, checked));
	return (rotate_chunk(t, size, checked));
}

int	chunk(t_container *t, int chunk_size)
{
	int	chunk;
	int	size;
	int	checked;
	int	to_check;

	if (!t || chunk_size <= 0)
		return (0);
	chunk = chunk_size - 1;
	size = ft_lstsize(t->a);
	if (size == 3)
		return (sort_three(t));
	if (size == 5)
		return (sort_five(t));
	while (size > 0)
	{
		checked = 0;
		to_check = size;
		while (checked < to_check)
		{
			if (!process_chunk(t, chunk, &size, &checked))
				return (0);
		}
		chunk += chunk_size;
	}
	return (1);
}

void medium_algo(t_hold_list *result,t_container *t)
{
	assign_rank(t->a);
	chunk(t,ft_sqrt(result->size));
	sort_back(t);
}