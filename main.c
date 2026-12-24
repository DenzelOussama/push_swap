/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 18:06:30 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/24 11:07:27 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	main(int argc, char **argv)
{
	t_hold_list *head;
	t_hold_list *result;
	t_container container;
	t_container *p;
	t_stack *current;

	p = &container;
	head = malloc(sizeof(t_hold_list));
	if (!head)
		return (1);
	ft_init(&head);
	result = parsing(argc, argv, &head);
	if (!result)
		printf("Error\n");
	else
	{
		tozero(p);
		p->a = result->start;
		printf("Before chunk: %u\n", ft_lstsize(p->a));
		assign_rank(p->a);
		printf("Starting chunk...\n");
		if (!chunk(p, ft_sqrt(result->size)))
		{
			printf("CHUNK FAILED\n");
			return (1);
		}
		printf("CHUNK FINISHED\n");

		printf("Starting sort_back...\n");
		if (sort_back(p) == -1)
		{
			printf("SORT_BACK FAILED\n");
			return (1); 
		}
		printf("SORT_BACK FINISHED\n");
		printf("------------------OPERATIONS COUNETER------------------\n");
		printf("sa: %d\n", p->operation.sa);
		printf("pb: %d\n", p->operation.pb);
		printf("pa: %d\n", p->operation.pa);
		printf("ra: %d\n", p->operation.ra);
		printf("rra: %d\n", p->operation.rra);

		current = p->a;
		printf("-----------------STACK A-----------------\n");
		while (current)
		{
			printf("%d\n", current->n);
			current = current->next;
		}
		printf("---------- STACK B ----------\n");
		current = p->b;
		while (current)
		{
			printf("%d (pos: %d)\n", current->n, current->position);
			current = current->next;
		}
	}
	return (0);
}