/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 21:11:47 by olgarh            #+#    #+#             */
<<<<<<< HEAD
/*   Updated: 2026/12/24 20:44:34 by kbaaalla         ###   ########.fr       */
=======
/*   Updated: 2026/12/25 10:10:26 by olgarh           ###   ########.fr       */
>>>>>>> 20fb9c0 (fixed simple)
/*                                                                            */
/* ************************************************************************** */

#include "../../push_swap.h"

<<<<<<< HEAD
// static void	ft_print_stack(t_stack *a)
// {
// 	while (a)
// 	{
// 		printf("%d ", a->n);
// 		a = a->next;
// 	}
// }
static t_stack	*ft_find_min(t_stack *a)
=======
static void	ft_print_sk(t_stack *a)
{
	while (a)
	{
		printf("%d ", a->n);
		a = a->next;
	}
}
t_stack	*ft_find_min(t_stack *a)
>>>>>>> 20fb9c0 (fixed simple)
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
static int	ft_checkifsorted(t_stack *a)
{
	while (a->next)
	{
		if (a->n > a->next->n)
			return (0);
		a = a->next;
	}
	return (1);
}
<<<<<<< HEAD
// static void	algo_three(t_hold_list *result, t_container *p)
=======
// void	algo_three(t_hold_list *result, t_container *p)
>>>>>>> 20fb9c0 (fixed simple)
// {
// 	t_stack *current;
// 	t_stack *min;
// 	current = min = p->a;
// 	if(p->a->n > p->a->next->n )
// 		swap_operation(p,"sa");
// 	else
		
// }
void	simple_algo(t_hold_list **result, t_container **p)
{
	int		many_indexes;
	t_stack	*min_ptr;

	(*p)->a = (*result)->start;
	(*p)->b = NULL;
	many_indexes = (*result)->size;
	if (ft_checkifsorted((*p)->a))
		return ;
	// if ((*result)->size <= 3)
	// {
	// 	algo_three(*result, *p);
	// 	return ;
	// }
	// else if ((*result)->size <= 5)
	// {
	// 	algo_five(*result, *p);
	// 	return ;
	// }
	while (many_indexes)
	{
		min_ptr = ft_find_min((*p)->a);
		if (many_indexes > 1)
			while (min_ptr->position != 0)
			{
				if (min_ptr->position >= many_indexes / 2)
				{
					reverse_rotate_operation(*p, "rra");
					min_ptr->position = (min_ptr->position + 1) % many_indexes;
					ft_change_position((*p)->a);
				}
				else
				{
					rotate_operation(*p, "ra");
					min_ptr->position = (min_ptr->position - 1) % many_indexes;
					ft_change_position((*p)->a);
				}
				if (ft_checkifsorted((*p)->a))
					break ;
			}
		push_operation(*p, "pb");
		if (ft_checkifsorted((*p)->a))
			break ;
		many_indexes--;
	}
	while ((*result)->size)
	{
		push_operation(*p, "pa");
		(*result)->size -= 1;
	}
}

// int	main(int argc, char **argv)
// {
// 	t_hold_list	*head;
// 	t_hold_list	*result;
// 	t_container	*p;

<<<<<<< HEAD
// 	head = malloc(sizeof(t_hold_list));
// 	p = malloc(sizeof(t_container));
// 	if (!head)
// 		return (1);
// 	ft_init(&head);
// 	result = parsing(argc, argv, &head);
// 	if (!result)
// 		printf("Error\n");
// 	else
// 	{
// 		// chunk(p,result->size);
// 		// simple_algo(&result, &p);
// 		// if(!ft_strcmp(result->algo_flag,"--simple"))
// 		// printf("%f",compute_disorder(p->a));
// 		simple_algo(&result, &p);
// 		// else if(!ft_strcmp(result->algo_flag,"--medium"))
// 		// 	chunk(p,result->size );
// 		// else if(!ft_strcmp(result->algo_flag,"--complex"))
// 		// 	complex(&result, &p);
// 		// rra pb ra pb pb ra pb pa pa pa pa
// 		// printf("finale stack b:\n");
// 		// ft_print_stack(p->b);
// 		// printf("finale stack a:\n");
// 		ft_print_stack(p->a);
// 	}
// 	return (0);
// }
=======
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
		// chunk(p,result->size);
		// simple_algo(&result, &p);
		if(!ft_strcmp(result->algo_flag,"--simple"))
		// printf("%f",compute_disorder(p->a));
			simple_algo(&result, &p);
		// else if(!ft_strcmp(result->algo_flag,"--medium"))
		// 	chunk(p,result->size );
		// else if(!ft_strcmp(result->algo_flag,"--complex"))
		// 	complex(&result, &p);
		// rra pb ra pb pb ra pb pa pa pa pa
		// printf("finale stack b:\n");
		// ft_print_stack(p->b);
		// printf("finale stack a:\n");
		ft_print_sk(p->a);
	}
	return (0);
}
>>>>>>> 20fb9c0 (fixed simple)
