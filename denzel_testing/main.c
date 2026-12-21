/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 17:20:41 by olgarh            #+#    #+#             */
/*   Updated: 2026/12/21 09:10:01 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

int	main(int argc, char **argv)
{
	t_hold_list *head;
	t_stack *temp_prev;
	t_hold_list *result;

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
		temp_prev = result->tail;
		while (result->start)
		{
			printf("using head :%d\n", result->start->number);
			result->start = result->start->next;
		}
		printf("---------testing reading with prev---------\n");
		while (temp_prev)
		{
			printf("using prev :%d\n", temp_prev->number);
			temp_prev = temp_prev->prev;
		}
		printf("is bench: %d\n", head->is_bench);
		printf("the algo chosen: %s\n", head->algo_flag);
	}
	return (0);
}