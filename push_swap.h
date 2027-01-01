/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olgarh <olgarh@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 00:58:16 by kbaaalla          #+#    #+#             */
/*   Updated: 2027/01/01 10:14:45 by olgarh           ###   ########.fr       */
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
	int				sa;
	int				sb;
	int				ss;
	int				pa;
	int				pb;
	int				ra;
	int				rb;
	int				rr;
	int				rra;
	int				rrb;
	int				rrr;
}					t_op;

typedef struct s_stack
{
	struct s_stack	*next;
	struct s_stack	*prev;
	int				n;
	int				position;
}					t_stack;

typedef enum e_strategy
{
	ADAPTIVE,
	SIMPLE,
	MEDIUM,
	COMPLEX
}					t_strategy;

typedef struct s_container
{
	t_stack			*a;
	t_stack			*b;
	t_op			operation;
	t_strategy		strategy;
	int				is_bench;
	int				size;
	double			disorder;
	char			*complexity;
}					t_container;

/* operations, parsing and libft prototypes you still use */
int					sort_three(t_container *c);
int					sort_five(t_container *c);
int					sort_back(t_container *c);
void				simple_algo(t_container *c);
void				medium_algo(t_container *c);
void				complex_algo(t_container *c);
void				adaptive(t_container **c);
/* Initialization and memory */
void				tozero(t_container *c);
void				*ft_memset(void *s, int c, size_t n);
void				ft_bzero(void *s, size_t n);
void				*ft_calloc(size_t nmemb, size_t size);
/* Linked list */
t_stack				*ft_lstnew(int n);
t_stack				*ft_lstlast(t_stack *lst);
unsigned int		ft_lstsize(t_stack *lst);
void				ft_lstadd_front(t_stack **lst, t_stack *new);
void				ft_lstadd_back(t_stack **lst, t_stack *new);
/* Parsing */
t_container			*parsing(int argc, char **argv, t_container **head);
int					ft_strcmp(char *s1, char *s2);
char				**ft_split(char const *s, char c);
char				*ft_substr(char const *s, unsigned int start, size_t len);
ssize_t				ft_newatoi(const char *nptr);
void				ft_free_stack(t_stack *stack);
/* Operations */
int					push_operation(t_container *stacks, char *op);
int					swap_operation(t_container *stacks, char *op);
int					rotate_operation(t_container *stacks, char *op);
int					reverse_rotate_operation(t_container *stacks, char *op);
/* Stack utilities */
int					ft_sqrt(int n);
int					ft_checkifsorted(t_stack *a);
void				ft_change_position(t_stack *stack);
void				assign_rank(t_stack *stack);
/* Benchmark */
double				compute_disorder(t_stack *a);
void				print_bench(t_container *c);

int					ft_check_duplicate(t_stack *head, int nb);
int					ft_check_number(char *str);
int					ft_check_flag(char **str, int *i, t_container **change);
int					ft_compare_flag(char *flag, t_container **change);
size_t				ft_strlen(const char *s);

#endif
