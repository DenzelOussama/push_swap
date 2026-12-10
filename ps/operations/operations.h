/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 01:04:21 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/10 02:30:40 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef OPERATIONS_H
# define OPERATIONS_H

# include <stdio.h> // test library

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

//that's a container contain both stacks and the operations data type contain all operations 
typedef struct s_container
{
	t_stack			*a;
	t_stack			*b;
	t_op			operation;
}					t_container;

unsigned int		stacksize(t_stack *lst); // size of the stack 
void				tozero(t_container *C); // initialize the operations to 0 , and stacks to NULL
t_stack             *stacklast(t_container *c); //get the last node of the stack {need to build i'll do it tomorrow}

#endif