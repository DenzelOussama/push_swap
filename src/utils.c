/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olgarh <olgarh@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 10:08:10 by kbaaalla          #+#    #+#             */
/*   Updated: 2027/01/01 10:14:10 by olgarh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

int	ft_sqrt(int n)
{
	int	result;

	result = 0;
	while (result * result <= n)
		result++;
	return (result - 1);
}

void	ft_free_stack(t_stack *stack)
{
	t_stack	*next;

	while (stack)
	{
		next = stack->next;
		free(stack);
		stack = next;
	}
}

int	ft_checkifsorted(t_stack *a)
{
	while (a->next)
	{
		if (a->n > a->next->n)
			return (0);
		a = a->next;
	}
	return (1);
}

void	ft_change_position(t_stack *stack)
{
	int	i;

	i = 0;
	if (!stack)
		return ;
	while (stack)
	{
		stack->position = i;
		i++;
		stack = stack->next;
	}
}

void	assign_rank(t_stack *stack)
{
	t_stack	*compare;
	t_stack	*current;

	current = stack;
	while (current)
	{
		current->position = 0;
		compare = stack;
		while (compare)
		{
			if (compare->n < current->n)
				current->position++;
			compare = compare->next;
		}
		current = current->next;
	}
}
