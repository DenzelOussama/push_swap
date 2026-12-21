/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olgarh <olgarh@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 16:35:31 by olgarh            #+#    #+#             */
/*   Updated: 2026/12/21 19:15:45 by olgarh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../push_swap.h"

// my algo:
// define an int position to know position of node you on,
// find the smallest number in the linked list
// define its position, because if position is >= size of node/2 use rra,
// if the opposite use ra
// keep moving till it reaches the first position
// then push it to stack b and delete it from a
// keep doing this till a is empty
// b automaticlly sorted decending
// start pushing to a till b is empty, a is sorted perfectlly

void	algo_simple(t_hold_list *res, t_container *p)
{
	int		min;
	int		number;
	t_stack	*temp;
	size_t	holder_size;

	min = 2147483647;
	holder_size = res->size;
	while (p->a)
	{
		number = p->a->n;
		if (number < min)
		{
			min = number;
			if (p->a->position >= (res->size - 1) / 2)
			{
				while (p->a->position % ((res->size) - 1))
				{
					reverse_rotate_operation(p, "rra");
					p->a->position = p->a->position + 1;
				}
			}
			else
			{
				while (p->a->position % ((res->size) - 1))
				{
					reverse_rotate_operation(p, "ra");
					p->a->position = p->a->position - 1;
				}
			}
		}
		p->a->next->position = --holder_size;
		p->a = p->a->next;
	}
	temp = p->b;
	while (temp)
	{
		printf("%d\n", temp->n);
		temp = temp->next;
	}
	// printf("number:%d its position: %d", min,temp->position );
}

int	main(int argc, char **argv)
{
	t_hold_list *head;
	t_hold_list *result;
	t_container container;
	t_container *p;
	t_stack *second_stack = malloc(sizeof(t_stack));
	size_t i;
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
		p->b = second_stack;
		algo_simple(result, p);
	}
	return (0);
}