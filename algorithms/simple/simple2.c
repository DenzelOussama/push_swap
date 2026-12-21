/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olgarh <olgarh@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 16:35:31 by olgarh            #+#    #+#             */
/*   Updated: 2026/12/21 17:58:40 by olgarh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../push_swap.h"


// update:
// i changed in the header file the list so it have a pisition now:
// typedef struct s_operations
// {
// 	int				pa;
// 	int				pb;
// 	int				sa;
// 	int				ss;
// 	int				sb;
// 	int				rr;
// 	int				rb;
// 	int				ra;
// 	int				rra;
// 	int				rrb;
// 	int				rrr;
// }					t_op;

// // Doubly linked list
// typedef struct s_stack
// {
// 	struct s_stack	*next;
// 	struct s_stack	*prev;
// 	int				n;
// 	int				position;
// }					t_stack;

// // that's a container (two stacks & ops )
// typedef struct s_container
// {
// 	t_stack			*a;
// 	t_stack			*b;
// 	t_op			operation;
// }					t_container;

// typedef struct s_hold_list
// {
// 	t_stack			*start;
// 	t_stack			*tail;
// 	char			*algo_flag;
// 	int				is_bench;
// 	size_t			size;
// }		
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

void	ft_lstdelone(t_stack *lst)
{
	if (!lst )
		return ;
	free(lst);
}
t_stack *ft_find_min(t_stack	*a)
{
    int min = 2147483647;
    t_stack *output;
    while(a)
    {
        if(a->n <= min)
        {
            output = a;
            min = a->n;
        }
        a = a->next;
    }
    return(output);
}
void	algo_simple(t_hold_list *res, t_container *p)
{

	t_stack	*temp;
    t_stack *test;
    size_t amount_nodes;

    amount_nodes = res->size ;
	while (p->a)
	{
        test = ft_find_min(p->a);
        if (test->position >= amount_nodes / 2)
        {
            while (test->position % amount_nodes)
            {
                reverse_rotate_operation(p, "rra");
                test->position =(test->position + 1) ;
                test->position %=amount_nodes;
            }
        }
        else
        {
            while (test->position % (res->size))
            {
                reverse_rotate_operation(p, "ra");
                test->position =(test->position - 1);
            }
                test->position %=amount_nodes;
        }
        push_operation(p, "pb");
		// ft_lstdelone(test);
        // a->next->prev = a->prev;
        // a->prev->next = a->next;
		// ft_lstdelone(test);
        amount_nodes-=1;
		p->a= p->a->next;
	}
    	temp = p->b;
	while (temp)
	{
		printf("position:%d, number:  %d\n", temp->position,temp->n);
		temp = temp->next;
	}
}

int	main(int argc, char **argv)
{
	t_hold_list *head;
	t_hold_list *result;
	t_container container;
	t_container *p;
	t_stack *second_stack = malloc(sizeof(p->a));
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