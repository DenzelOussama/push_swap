/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olgarh <olgarh@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 00:58:16 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/29 00:45:59 by olgarh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdio.h> // test library
# include <stdlib.h>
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
	int				position;
}					t_stack;

// that's a container (two stacks & ops )
typedef struct s_container
{
	t_stack			*a;
	t_stack			*b;
	t_op			operation;
}					t_container;

typedef struct s_hold_list
{
	t_stack			*start;
	t_stack			*tail;
	char			*algo_flag;
	int				is_bench;
	size_t			size;
	double			disorder;
	char			*complexity;
}					t_hold_list;

// operations functions
void				tozero(t_container *c);
int					reverse_rotate_operation(t_container *stacks, char *op);
int					swap_operation(t_container *stacks, char *op);
int					push_operation(t_container *stacks, char *op);
int					rotate_operation(t_container *stacks, char *op);
void				*ft_memset(void *s, int c, size_t n);
void				ft_bzero(void *s, size_t n);
void				ft_lstadd_front(t_stack **lst, t_stack *new);

// disorder
double				compute_disorder(t_stack *a);

// parsing's functions:
t_stack				*ft_lstnew(int nb);
void				ft_init(t_hold_list **head);
void				*ft_calloc(size_t nmemb, size_t size);
t_stack				*ft_lstlast(t_stack *lst);
unsigned int		ft_lstsize(t_stack *lst);
void				ft_lstadd_back(t_stack **lst, t_stack *new);
t_hold_list			*parsing(int argc, char **argv, t_hold_list **head);
int					ft_strcmp(char *s1, char *s2);
char				**ft_split(char const *s, char c);
char				*ft_substr(char const *s, unsigned int start, size_t len);
ssize_t				ft_newatoi(const char *nptr);

// update positions:
void				ft_change_position(t_stack *stack);
void				ft_print_stack(t_stack *a);

// assign rank funct
void				assign_rank(t_stack *stack);

int					ft_checkifsorted(t_stack *a);

// algorithms
int					chunk(t_container *t, int chunk_size);
int					ft_sqrt(int n);
int					sort_back(t_container *p);
int					sort_three(t_container *t);

int					sort_five(t_container *t);
// algos:
t_stack				*simple_algo(t_hold_list **result, t_container **p);
void				medium_algo(t_hold_list *result, t_container *t);
t_stack				*complex_algo(t_container **p, t_hold_list **list);
t_stack				*adaptive(t_hold_list **t, t_container **p);
// bench
void				print_bench(t_hold_list *t, t_container *c);
#endif
