/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helpers.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 02:01:53 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/15 14:35:35 by kbaaalla         ###   ########.fr       */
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
*/
t_stack	*stacklast(t_stack *head)
{
	t_stack	*last;

	if (!head)
		return (NULL);
	last = (head)->prev;
	return (last);
}

/* this function swap two stacks */
int	swap(t_stack *x)
{
	t_stack	tmp;
	t_stack	*p;

	if (!x || stacksize(x) == 1)
		return (0);
	tmp.n = x->n;
	p = x->next;
	x->n = p->n;
	p->n = tmp.n;
	return (1);
}

int	sa(t_container *stacks)
{
	if (swap(stacks->a) == 1)
	{
		stacks->operation.sa++;
		write(1, "sa\n", 3);
	}
	return (stacks->operation.sa);
}

int	sb(t_container *stacks)
{
	if (swap(stacks->b) == 1)
	{
		stacks->operation.sb++;
		write(1, "sb\n", 3);
	}
	return (stacks->operation.sb);
}

int	ss(t_container *stacks)
{
	if (stacksize(stacks->a) < 2 && stacksize(stacks->b) < 2)
		return (0);
	swap(stacks->a);
	swap(stacks->b);
	stacks->operation.ss++;
	write(1, "ss\n", 3);
	return (stacks->operation.ss);
}

static void	remove_head(t_stack **s, t_stack *save)
{
	if (stacksize(*s) == 1)
		*s = NULL;
	else
	{
		*s = save->next;
		(*s)->prev = save->prev;
		(save->prev)->next = *s;
	}
}

static void	insert_head(t_stack **d, t_stack *save)
{
	t_stack	*last;

	if (!*d)
	{
		save->next = save;
		save->prev = save;
		*d = save;
	}
	else
	{
		last = (*d)->prev;
		last->next = save;
		save->next = *d;
		save->prev = (*d)->prev;
		(*d)->prev = save;
		*d = save;
	}
}

int	push(t_stack **s, t_stack **d)
{
	t_stack	*save;

	if (!s || !d || !*s)
		return (0);
	save = *s;
	remove_head(s, save);
	insert_head(d, save);
	return (1);
}

int	pa(t_container *stacks)
{
	if (push(&stacks->b, &stacks->a) == 1)
	{
		stacks->operation.pa++;
		write(1, "pa\n", 3);
	}
	return (stacks->operation.pa);
}

int	pb(t_container *stacks)
{
	if (push(&stacks->a, &stacks->b) == 1)
	{
		stacks->operation.pb++;
		write(1, "pb\n", 3);
	}
	return (stacks->operation.pb);
}

int rotate(t_stack **stacks)
{
	if (!stacks || !*stacks || stacksize(*stacks) < 2)
		return(0);
	*stacks = (*stacks)->next;
	return(1);
}

int ra(t_container *stacks)
{
	if (rotate(&stacks->a) == 1)
	{
		stacks->operation.ra++;
		write(1, "ra\n", 3);
	}
	return (stacks->operation.ra);
}

int rb(t_container *stacks)
{
	if (rotate(&stacks->b) == 1)
	{
		stacks->operation.rb++;
		write(1, "rb\n", 3);
	}
	return (stacks->operation.rb);
}

int rr(t_container *stacks)
{
	if (stacksize(stacks->a) < 2 && stacksize(stacks->b) < 2)
		return (0);
	rotate(&stacks->a);
	rotate(&stacks->b);
	stacks->operation.rr++;
	write(1, "rr\n", 3);
	return (stacks->operation.rr);
}

int reverse_rotate(t_stack **stacks)
{
	if (!stacks || !*stacks || stacksize(*stacks) < 2)
		return(0);
	*stacks = (*stacks)->prev;
	return(1);
}

int rra(t_container *stacks)
{
	if (reverse_rotate(&stacks->a) == 1)
	{
		stacks->operation.rra++;
		write(1, "rra\n", 4);
	}
	return (stacks->operation.rra);
}

int rrb(t_container *stacks)
{
	if (reverse_rotate(&stacks->b) == 1)
	{
		stacks->operation.rrb++;
		write(1, "rrb\n", 4);
	}
	return (stacks->operation.rrb);
}

int rrr(t_container *stacks)
{
	if (stacksize(stacks->a) < 2 && stacksize(stacks->b) < 2)
		return (0);
	reverse_rotate(&stacks->a);
	reverse_rotate(&stacks->b);
	stacks->operation.rrr++;
	write(1, "rrr\n",4 );
	return (stacks->operation.rrr);
}

static int rotations (t_container *stacks , char *op)
{
	if (strcmp(op, "rra") == 0)
	{
		if (reverse_rotate(&stacks->a) == 1)
		{
			stacks->operation.rra++;
			write(1, "rra\n", 4);
			return (stacks->operation.rra);
		} 
	}else if (op == "rb") 
	{
		if (reverse_rotate(&stacks->b) == 1)
		{
			stacks->operation.rrb++;
			write(1, "rrb\n", 4);
			return (stacks->operation.rrb);
		}
	} else if (op == "rrr") 
	{
		if (stacksize(stacks->a) < 2 && stacksize(stacks->b) < 2)
			return (0);
		reverse_rotate(&stacks->a);
		reverse_rotate(&stacks->b);
		stacks->operation.rrr++;
		write(1, "rrr\n",4 );
		return (stacks->operation.rrr);
	}
	return(1);
}