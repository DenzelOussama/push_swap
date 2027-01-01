/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olgarh <olgarh@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 18:06:30 by kbaaalla          #+#    #+#             */
/*   Updated: 2027/01/01 08:54:31 by olgarh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf/ft_printf.h"
#include "push_swap.h"

static void	ft_pars_init(t_container *c)
{
	c->a = NULL;
	c->b = NULL;
	c->strategy = ADAPTIVE;
	c->is_bench = 0;
	c->size = 0;
	c->disorder = 0;
	c->complexity = "O(n²)";
	c->operation = (t_op){0};
}

static void	ft_run(t_container *c)
{
	if (c->strategy == SIMPLE)
		simple_algo(c);
	else if (c->strategy == MEDIUM)
		medium_algo(c);
	else if (c->strategy == COMPLEX)
		complex_algo(c);
	else
		adaptive(&c);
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
	if (t->a)
		ft_free_stack(t->a);
	if (t->b)
		ft_free_stack(t->b);
	free(t);
}

int	main(int argc, char **argv)
{
	t_container	*p;

	if (argc == 1)
		return (0);
	p = malloc(sizeof(t_container));
	if (!p)
		return (1);
	ft_pars_init(p);
	if (!parsing(argc, argv, &p))
		ft_printf(2, "Error\n");
	else
	{
		if (ft_checkifsorted(p->a))
		{
			if (p->is_bench == 1)
				print_bench(p);
			ft_cleanup(p);
			return (0);
		}
		p->disorder = compute_disorder(p->a);
		ft_run(p);
		if (p->is_bench == 1)
			print_bench(p);
	}
	ft_cleanup(p);
	return (0);
}
