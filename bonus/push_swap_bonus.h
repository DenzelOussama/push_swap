/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap_bonus.h                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 16:08:35 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/28 22:14:41 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_BONUS_H
# define PUSH_SWAP_BONUS_H
# include <stdlib.h>
# include <unistd.h>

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

typedef struct s_hold_list
{
	t_stack			*start;
	t_stack			*tail;
	size_t			size;
}					t_hold_list;

t_hold_list			*parsing(int argc, char **argv, t_hold_list **head);
t_stack				*ft_lstnew(int nb);
t_stack				*ft_lstlast(t_stack *lst);
void				ft_lstadd_back(t_stack **lst, t_stack *new);
ssize_t				ft_atoi(const char *nptr);
int					ft_check_duplicate(t_stack *head, int nb);
int					ft_check_number(char *str);
// operations
int					swap_operation(t_container *stacks, char *op);
int					rotate_operation(t_container *stacks, char *op);
int					reverse_rotate_operation(t_container *stacks, char *op);
int					push_operation(t_container *stacks, char *op);
void				ft_lstadd_front(t_stack **lst, t_stack *new);
void				ft_bzero(void *s, size_t n);
void				*ft_memset(void *s, int c, size_t n);
void				tozero(t_container *c);
int					ft_strcmp(char *s1, char *s2);
size_t				ft_strlen(char *str);
char				**ft_split(char const *s, char c);
unsigned int		ft_lstsize(t_stack *lst);
char				*ft_substr(char const *s, unsigned int start, size_t len);
void				ft_init(t_hold_list **head);
void				*ft_calloc(size_t nmemb, size_t size);
// validations
int					validate_instructions(char *line);
void				execute_instructions(t_container *t, char *line);
int					checker(t_container *t);
#endif