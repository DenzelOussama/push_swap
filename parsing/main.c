/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olgarh <olgarh@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 12:44:54 by olgarh            #+#    #+#             */
/*   Updated: 2026/12/30 15:56:28 by olgarh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"
#include <stdio.h>

static void	ft_pars_init(t_container *c)
{
	c->a = NULL;
	c->b = NULL;
	c->strategy = ADAPTIVE;
	c->is_bench = 0;
	c->size = 0;
	c->disorder = 0;
	c->complexity = NULL;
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
		adaptive(c);
}
static void ft_lstclear(t_stack **x)
{
    t_stack *temp;
    while(*x)
    {
        temp = (*x)->next;
        free(*x);
        *x = temp;
    }
}
int	main(int argc, char **argv)
{
	t_container *c;
	t_stack *temp;
	if (argc < 2)
		return (0);
    c = malloc(sizeof(t_container));
    if(!c)
        return (0);
	ft_pars_init(c);
	if (!parsing(argc, argv, &c))
		ft_printf(2, "Error\n");
	else if (!ft_checkifsorted(c->a))
	{
		c->disorder = compute_disorder(c->a);
		// printf("%f\n", c->disorder);
		ft_run(c);
		// if (c->is_bench == 1)
		// 	print_bench(c);
	}
    //if parsing fails or we free nodes
	ft_lstclear(&(c->a));
    free(c->a);
	ft_lstclear(&(c->b));
	return (0);
}