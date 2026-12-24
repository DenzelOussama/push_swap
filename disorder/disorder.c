/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 00:53:54 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/24 13:20:49 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

double	compute_disorder(t_stack *a)
{
	t_stack	*i;
	t_stack	*j;
	size_t	mistakes;
	size_t	total_pairs;

	if (!a)
		return (0.0);
	mistakes = 0;
	total_pairs = 0;
	i = a;
	while (i)
	{
		j = i->next;
		while (j)
		{
			total_pairs++;
			if (i->n > j->n)
				mistakes++;
			j = j->next;
		}
		i = i->next;
	}
	if (!total_pairs)
		return (0.0);
	return ((double)mistakes / (double)total_pairs);
}
