/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olgarh <olgarh@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 18:06:30 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/26 22:12:52 by olgarh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdio.h>

static void	ft_pstk(t_stack *a)
{
	while (a)
	{
		printf("%d ", a->n);
		a = a->next;
	}
}


int	main(int argc, char **argv)
{
	t_hold_list *head;
	t_hold_list *result;
	// t_container container;
	t_container *p;

	p = malloc(sizeof(t_container));
	head = malloc(sizeof(t_hold_list));
	if (!head)
		return (1);
	ft_init(&head);
	result = parsing(argc, argv, &head);
	if (!result)
		printf("Error\n");
	else
	{
		if (!ft_strcmp(result->algo_flag, "--medium"))
		{
			tozero(p);
			p->a = result->start;
			assign_rank(p->a);
			if (result->size == 3)
			{
				chunk(p, ft_sqrt(result->size));
			}
			else if (result->size == 5)
			{
				chunk(p, ft_sqrt(result->size));
			}
			else
			{
				chunk(p, ft_sqrt(result->size));
				sort_back(p);
			}
			if(result->is_bench == 1)
				print_bench(result,p);
		}
		else if (!ft_strcmp(result->algo_flag, "--simple"))
		{
			simple_algo(&result, &p);
		}
		else if (!ft_strcmp(result->algo_flag, "--complex"))
		{
			p->a = result->start;
			
			complex_algo(&p);
			
		}
		// ft_pstk(p->a);
	}
	return (0);
}