/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap_bonus.h                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 16:08:35 by kbaaalla          #+#    #+#             */
/*   Updated: 2027/01/01 12:36:33 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_BONUS_H
# define PUSH_SWAP_BONUS_H
# include <stdlib.h>
# include <unistd.h>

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

int					checker(t_container *t);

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
/* Operations */
int					push_operation(t_container *stacks, char *op);
int					swap_operation(t_container *stacks, char *op);
int					rotate_operation(t_container *stacks, char *op);
int					reverse_rotate_operation(t_container *stacks, char *op);

int					ft_check_duplicate(t_stack *head, int nb);
int					ft_check_number(char *str);
size_t				ft_strlen(const char *s);
void				ft_pars_init(t_container *c);
int					validate_instructions(char *line);
void				execute_instructions(t_container *t, char *line);

#endif