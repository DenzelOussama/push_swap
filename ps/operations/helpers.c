/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helpers.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 02:01:53 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/10 02:35:47 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "operations.h"

/*  size of a stack it's similar to lstsize but different cuz we're working 
on doubly linked lists so we have the prev and the next .
so in a simple words the last node of our list his next have the adress
of our first node , (cuz doubly) .
*/
unsigned int	stacksize(t_stack *lst)
{
	unsigned int	i;
	t_stack			*tmp;

	tmp = lst;
	if (!lst)
		return (0);
	lst = lst->next;
	i = 1;
	if (lst == tmp)
		return (i);
	while (lst != tmp)
	{
		lst = lst->next;
		i++;
	}
	return (i);
}

/*
	this is fucntions basically initialize the operations with 0 and the both
	stacks to null (check them in main ) .
*/

void	tozero(t_container *c)
{
	c->a = NULL;
	c->b = NULL;
	c->operation.pa = 0;
	c->operation.pb = 0;
	c->operation.sa = 0;
	c->operation.ss = 0;
	c->operation.sb = 0;
	c->operation.rr = 0;
	c->operation.rb = 0;
	c->operation.ra = 0;
	c->operation.rra = 0;
	c->operation.rrb = 0;
	c->operation.rrr = 0;
}

/*
	this functions is looking for the last node in the stack i'll build it
	tomorow nchallah .
*/
t_stack     *stacklast(t_container *c)
{
    
}

/*
check it out the roadmap if u care @structure_of_operations.md  .
i'll follow up tomorow don't touch it plz .
*/