/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 18:06:30 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/29 20:43:40 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf/ft_printf.h"
#include "push_swap.h"

static void	ft_pstk(t_stack *a)
{
	while (a)
	{
		printf("%d ", a->n);
		a = a->next;
	}
}

int	main(int argc, char **argv)
{
	t_hold_list *head;
	t_hold_list *result;
	// t_container container;
	t_container *p;

	p = malloc(sizeof(t_container));
	head = malloc(sizeof(t_hold_list));
	if (!head)
		return (1);
	ft_init(&head);
	result = parsing(argc, argv, &head);
	if (!result)
		ft_printf(2, "Error\n");
	else
	{
		if (ft_checkifsorted(result->start))
			return (0);
		result->disorder = compute_disorder(result->start);
		tozero(p);
		printf("%f\n", result->disorder);
		if (!ft_strcmp(result->algo_flag, "--medium"))
		{
			tozero(p);
			p->a = result->start;
			medium_algo(result, p);
		}
		else if (!ft_strcmp(result->algo_flag, "--complex"))
		{
			tozero(p);
			p->a = result->start;
			complex_algo(&p, &result);
		}
		else if (!ft_strcmp(result->algo_flag, "--simple"))
			simple_algo(&result, &p);
		else if (!ft_strcmp(result->algo_flag, "--adaptive"))
			adaptive(&result, &p);
			
		if (result->is_bench == 1)
			print_bench(result, p);
		// ft_print_stack(result->start);
	}
	return (0);
}