/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 18:06:30 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/21 10:30:11 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	main(int argc, char **argv)
{
	t_hold_list	*head;
	t_hold_list	*result;
	t_container	container;
	t_container	*p;
	t_stack		*current;
	size_t i;
	p = &container;

	head = malloc(sizeof(t_hold_list));
	if (!head)
		return (1);
	ft_init(&head);
	// head->start = NULL;
	// head->tail = NULL;
	// head->size = 0;
	// head->algo_flag = calloc(11, 1);
	// head->is_bench = 0;
	result = parsing(argc, argv, &head);
	if (!result)
		printf("Error\n");
	else
	{
		tozero(p);
		p->a = result->start;
		swap_operation(p, "sa");
		push_operation(p, "pa");
		rotate_operation(p, "ra");
		reverse_rotate_operation(p, "rra");

		current = p->a;
		i = 0;
		while (current && i < result->size)
		{
			printf("%d\n", current->n);
			current = current->next;
			i++;
		}
		printf("------------------OPERATIONS COUNETER------------------\n");
		printf("sa: %d\n", p->operation.sa);
		printf("pb: %d\n", p->operation.pb);
		printf("pa: %d\n", p->operation.pa);
		printf("ra: %d\n", p->operation.ra);
		printf("rra: %d\n", p->operation.rra);
    }
	return (0);
}