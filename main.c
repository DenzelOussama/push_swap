/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olgarh <olgarh@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 18:06:30 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/29 00:46:55 by olgarh           ###   ########.fr       */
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
	t_container *p;
	t_stack *s;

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
		p->a = result->start;
		s = result->start;
		printf("%f\n", result->disorder);
		if(result->size >=3)
			sort_three(p);
		else if(result->size>=5)
			sort_five(p);
		if (!ft_strcmp(result->algo_flag, "--medium"))
			medium_algo(result, p);
		else if (!ft_strcmp(result->algo_flag, "--complex"))
			s = complex_algo(&p, &result);
		else if (!ft_strcmp(result->algo_flag, "--simple"))
			s = simple_algo(&result, &p);
		else if (!ft_strcmp(result->algo_flag, "--adaptive"))
			s = adaptive(&result, &p);

		ft_print_stack(p->a);
			
		if (result->is_bench == 1)
			print_bench(result, p);
	}
	return (0);
}