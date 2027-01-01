/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 16:38:06 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/31 12:26:18 by kbaaalla         ###   ########.fr       */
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

static void	ft_cleanup(t_container *t)
{
	if (!t)
		return ;
	ft_free_stack(t->a);
	ft_free_stack(t->b);
	free(t->complexity);
	free(t);
}

static void	ft_check_result(t_container *t)
{
	if (checker(t) == 0)
		return ;
	if (is_sorted(t->a) && !t->b)
		write(1, "OK\n", 3);
	else
		write(1, "KO\n", 3);
}

int	main(int argc, char **argv)
{
	t_container	*t;
	t_container	*parsed;

	if (argc == 1)
		return (0);
	t = malloc(sizeof(t_container));
	if (!t)
		return (write(2, "Error\n", 6), 0);
	ft_pars_init(t);
	parsed = parsing(argc, argv, &t);
	if (!parsed)
	{
		ft_cleanup(t);
		write(2, "Error\n", 6);
		return (0);
	}
	t = parsed;
	ft_check_result(t);
	ft_cleanup(t);
	return (0);
}
