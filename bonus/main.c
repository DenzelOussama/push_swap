/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 16:38:06 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/29 11:11:28 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap_bonus.h"

static int	is_sorted(t_stack *a)
{
	t_stack	*current;

	if (!a)
		return (0);
	current = a;
	while (current && current->next)
	{
		if (current->n > current->next->n)
			return (0);
		current = current->next;
	}
	return (1);
}

static void	ft_free_stack(t_stack *stack)
{
	t_stack	*next;

	while (stack)
	{
		next = stack->next;
		free(stack);
		stack = next;
	}
}

static void	ft_cleanup(t_container *t, t_hold_list *head)
{
	if (t->a)
		ft_free_stack(t->a);
	else
		ft_free_stack(head->start);
	if (t->b)
		ft_free_stack(t->b);
	free(t);
	free(head);
}

static int	helper(t_container *t, t_hold_list *head)
{
	int	status;

	t->a = head->start;
	status = checker(t);
	if (status == 0)
		return (ft_cleanup(t, head), 0);
	if (is_sorted(t->a) && !t->b)
		return (ft_cleanup(t, head), write(1, "OK\n", 3), 0);
	else
		return (ft_cleanup(t, head), write(1, "KO\n", 3), 0);
}

int	main(int argc, char **argv)
{
	t_container	*t;
	t_hold_list	*head;

	if (argc == 1)
		return (0);
	t = malloc(sizeof(t_container));
	if (!t)
		return (0);
	tozero(t);
	head = malloc(sizeof(t_hold_list));
	if (!head)
		return (free(t), 0);
	ft_init(&head);
	if (!parsing(argc, argv, &head))
	{
		ft_cleanup(t, head);
		write(2, "Error\n", 6);
		return (0);
	}
	else
		helper(t, head);
	return (0);
}
