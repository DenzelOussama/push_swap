/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olgarh <olgarh@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 16:35:31 by olgarh            #+#    #+#             */
/*   Updated: 2026/12/22 18:09:37 by olgarh           ###   ########.fr       */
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

t_stack	*ft_find_min(t_stack *a)
{
	int		min;
	t_stack	*output;

	min = 2147483647;
	while (a)
	{
		if (a->n <= min)
		{
			output = a;
			min = a->n;
		}
		a = a->next;
	}
	return (output);
}
void	ft_print_stack(t_stack *a,int size)
{
	while (size)
	{
		printf("%d ", a->n);
		a = a->next;
		if(a)
            printf("-> ");
        size--;
	}
}
void	algo_simple(t_hold_list *stack, t_container *p)
{
	t_stack	*temp;
	t_stack	*test;
	size_t	amount_nodes;
	int haha = stack->size;

	amount_nodes = stack->size - 1;
	// while (haha)
	// {
        ft_print_stack(p->a,haha);
        printf("\n\n----------------------\n\n");
		test = ft_find_min(p->a);
		if (test->position >= amount_nodes / 2)
		{
			while (test->position % amount_nodes)
			{
				reverse_rotate_operation(p, "rra");
				test->position = (test->position + 1);
                if (!test->position % amount_nodes)
				    reverse_rotate_operation(p, "rra");
                    
			}
		}
		else
		{
			while (test->position % amount_nodes)
			{
				rotate_operation(p, "ra");
				test->position = (test->position - 1);
			}
			test->position %= amount_nodes;
		}
        //here do push to b
        haha--;
        ft_print_stack(p->a,haha);

		p->a = p->a->next;
	// }
    // ft_print_stack(p->b);

}

int	main(int argc, char **argv)
{
	t_hold_list *head;
	t_hold_list *result;
	t_container *p;

	head = malloc(sizeof(t_hold_list));
	p = malloc(sizeof(t_container));
	if (!head)
		return (1);
	ft_init(&head);
	result = parsing(argc, argv, &head);
	if (!result)
		printf("Error\n");
	else
	{
		p->a = result->start;
		p->b = NULL;
		algo_simple(result, p);
	}
	return (0);
}