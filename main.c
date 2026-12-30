/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olgarh <olgarh@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 18:06:30 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/30 22:55:31 by olgarh           ###   ########.fr       */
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
		adaptive(&c);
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
	t_container *p;


	p = malloc(sizeof(t_container));
	if (!p)
		return (1);
	ft_pars_init(p);
	if (!parsing(argc,argv,&p))
		ft_printf(2, "Error\n");
	else
	{
		ft_run(p);
		if (p->is_bench == 1)
			print_bench(p);
	}
	ft_lstclear(&(p->a));
	return (0);
}