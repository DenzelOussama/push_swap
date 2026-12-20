/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 18:06:30 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/20 18:17:27 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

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
        simple(result);
    }

    
	return (0);
}