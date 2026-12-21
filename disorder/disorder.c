/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olgarh <olgarh@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 00:53:54 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/21 15:28:31 by olgarh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

double	compute_disorder(t_stack *a)
{
	t_stack	*i;
	t_stack	*j;
	size_t		mistakes;
	size_t		total_pairs;

	if (!a)
		return (0.0);
	mistakes = 0;
	total_pairs = 0;
	i = a;
	while (i->next != a)
	{
		j = i->next;
		while (j != a)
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
