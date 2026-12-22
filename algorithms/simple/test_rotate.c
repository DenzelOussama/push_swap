/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_rotate.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olgarh <olgarh@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 21:11:47 by olgarh            #+#    #+#             */
/*   Updated: 2026/12/22 23:02:13 by olgarh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../push_swap.h"

void	ft_print_stack(t_stack *a)
{
	while (a)
	{
		printf("number: %d\n", a->n);
		a = a->next;
	}
}
t_stack	*ft_find_min(t_stack *a)
{
	int		min;
	t_stack	*output;

	min = 2147483647;
	output = NULL;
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
void simple_algo()
{




	
}
int	main(int argc, char **argv)
{
	t_hold_list *head;
	t_hold_list *result;
	t_container *p;
	int many_indexes;
	t_stack *min_ptr;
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
		many_indexes = result->size;
		while (many_indexes)
		{
			min_ptr = ft_find_min(p->a);
			while (min_ptr->position != 0)
			{
				// printf("position : %d number: %d\n",min_ptr->position,min_ptr->n);

				if (min_ptr->position >= many_indexes / 2)
				{
					reverse_rotate_operation(p, "rra");
					min_ptr->position = (min_ptr->position + 1) % many_indexes;
					ft_change_position(p->a);
				}
				else
				{
					rotate_operation(p, "ra");
					min_ptr->position = (min_ptr->position - 1) % many_indexes;
					ft_change_position(p->a);
				}
			}
			push_operation(p, "pb");
			// printf("stack a:\n");
			// ft_print_stack(p->a);	
			// 			printf("stack b:\n");
			many_indexes--;
		}
		// printf("finale stack b:\n");

		// ft_print_stack(p->b);
				while(result->size)
		{
			push_operation(p, "pa");
			result->size -=1;
		}
		// printf("finale stack a:\n");

		// ft_print_stack(p->a);
		// printf("finale stack b:\n");

		// ft_print_stack(p->a);

	}
	return (0);
}