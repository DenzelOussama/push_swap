/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olgarh <olgarh@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 16:35:31 by olgarh            #+#    #+#             */
/*   Updated: 2026/12/20 20:33:05 by olgarh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../push_swap.h"

//algo chosed : selection sort

// t_stack *selection_sort(t_stack *stack)
// {
    
// }

#include "../../push_swap.h"

int	main(int argc, char **argv)
{
	t_hold_list *head;
	t_stack *temp_prev;
	t_hold_list *result;

	head = malloc(sizeof(t_hold_list));
	if (!head)
		return (1);
	ft_init(&head);
	result = parsing(argc, argv, &head);
	if (!result)
		printf("Error\n");
	else
	{

	}
	return (0);
}