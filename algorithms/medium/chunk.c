/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   chunk.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 11:59:30 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/21 21:47:12 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../push_swap.h"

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
	while (size > 0)
	{
		checked = 0;
		to_check = size;
		while (checked < to_check)
		{
			if (t->a->position <= chunk)
			{
				if (push_operation(t, "pb"))
				{
					size--;
					checked++;
				}
				else
					return (0);
			}
			else
			{
				if (size > 1)
				{
					if (!rotate_operation(t, "ra"))
						return (0);
				}
				checked++;
			}
		}
		chunk += chunk_size;
	}
	return (1);
}
