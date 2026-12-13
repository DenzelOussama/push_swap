/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 01:04:21 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/13 16:09:14 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef OPERATIONS_H
# define OPERATIONS_H

# include <stdio.h> // test library
#include <unistd.h>

// all operations
typedef struct s_operations
{
	int				pa;
	int				pb;
	int				sa;
	int				ss;
	int				sb;
	int				rr;
	int				rb;
	int				ra;
	int				rra;
	int				rrb;
	int				rrr;
}					t_op;

// Doubly linked list
typedef struct s_stack
{
	struct s_stack	*next;
	struct s_stack	*prev;
	int				n;
}					t_stack;

// that's a container (two stacks & ops )
typedef struct s_container
{
	t_stack			*a;
	t_stack			*b;
	t_op			operation;
}					t_container;

unsigned int	stacksize(t_stack *lst); // size of the stack
void			tozero(t_container *c); // initialize (0,NULL)
int				sa(t_container *stacks);
int				sb(t_container *stacks);
int				ss(t_container *stacks);
int 			push(t_stack **s , t_stack **d);
t_stack			*stacklast(t_stack *head);
int				pb(t_container *stacks);
int				pa(t_container *stacks);
int				swap(t_stack *x);

#endif