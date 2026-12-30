/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_bench.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 18:21:30 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/29 22:40:43 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../ft_printf/ft_printf.h"
#include "../push_swap.h"

double	compute_disorder(t_stack *a)
{
	t_stack	*i;
	t_stack	*j;
	size_t	mistakes;
	size_t	total_pairs;

	if (!a)
		return (0.0);
	mistakes = 0;
	total_pairs = 0;
	i = a;
	while (i)
	{
		j = i->next;
		while (j)
		{
			total_pairs++;
			if (i->n > j->n)
				mistakes++;
			j = j->next;
		}
		i = i->next;
	}
	if (!total_pairs)
		return (0.0);
	return ((double)mistakes / (double)total_pairs);
}

static int	total_operations(t_op *op)
{
	int	total;

	if (!op)
		return (0);
	total = op->pa + op->pb + op->sa + op->ss + op->sb + op->rr + op->rb
		+ op->ra + op->rra + op->rrb + op->rrr;
	return (total);
}

static char	*strategy_name(t_container *t)
{
	if (!t)
		return (NULL);
	if (t->strategy == SIMPLE)
		return ("Simple");
	else if (t->strategy == MEDIUM)
		return ("Medium");
	else if (t->strategy == COMPLEX)
		return ("Complex");
	else if (t->strategy == ADAPTIVE)
		return ("Adaptive");
	return (NULL);
}

static char	*flag_checker(t_container *t)
{
	if (!t)
		return (NULL);
	if (t->strategy == SIMPLE)
		return ("O(n²)");
	else if (t->strategy == MEDIUM)
		return ("O(n√n)");
	else if (t->strategy == COMPLEX)
		return ("O(n log n)");
	else if (t->strategy == ADAPTIVE)
		return (t->complexity);
	return (NULL);
}

void	print_bench(t_container *c)
{
	double	disorder;
	int		total;
	char	*name;
	char	*complexity;

	if (!c)
		return ;
	disorder = c->disorder;
	total = total_operations(&c->operation);
	name = strategy_name(c);
	complexity = flag_checker(c);
	if (!name || !complexity)
		return ;
	ft_printf(2, "[bench] disorder: %f%%\n", disorder * 100.00);
	ft_printf(2, "[bench] strategy: %s / (%s)\n", name, complexity);
	ft_printf(2, "[bench] total_ops: %d\n", total);
	ft_printf(2, "[bench] sa: %d sb: %d ss: %d pa: %d pb: %d\n",
		c->operation.sa, c->operation.sb, c->operation.ss, c->operation.pa,
		c->operation.pb);
	ft_printf(2, "[bench] ra: %d rb: %d rr: %d rra: %d rrb: %d rrr: %d\n",
		c->operation.ra, c->operation.rb, c->operation.rr, c->operation.rra,
		c->operation.rrb, c->operation.rrr);
}
