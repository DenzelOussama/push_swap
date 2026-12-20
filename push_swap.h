/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 00:58:16 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/20 01:18:18 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdio.h> // test library
# include <unistd.h>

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

void				tozero(t_container *c);
int					reverse_rotate_operation(t_container *stacks, char *op);
int					swap_operation(t_container *stacks, char *op);
int					push_operation(t_container *stacks, char *op);
int					rotate_operation(t_container *stacks, char *op);
int					ft_strncmp(const char *s1, const char *s2, size_t n);
void				*ft_memset(void *s, int c, size_t n);
void				ft_bzero(void *s, size_t n);
double				compute_disorder(t_stack *a);
#endif