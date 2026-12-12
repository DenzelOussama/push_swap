#ifndef LIBPUSHSWAP_H
# define LIBPUSHSWAP_H
# define chosen_algo
# define isbench
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

// this struct will be the holder of values
// aka the stack
typedef struct s_list
{
	struct s_list	*next;
	int				number;
	struct s_list	*prev;
}					t_stack;

typedef struct s_hold_list
{
	t_stack			*start;
	char			algo_flag[10];
	int				is_bench;
	size_t			size;
	t_stack			*tail;
}					t_hold_list;

int					ft_atoi(const char *str);
t_stack				*ft_lstnew(int nb);

t_stack				*ft_lstlast(t_stack *lst);
unsigned int		ft_lstsize(t_stack *lst);
void				ft_lstadd_back(t_stack **lst, t_stack *new);

// int					parsing(int argc, char **argv, t_stack **lst);
// t_hold_list	*parsing(int argc, char **argv, t_hold_list **head);
t_hold_list	*parsing(int argc, char **argv, t_hold_list **head);


int					ft_strcmp(char *s1, char *s2);
char				**ft_split(char const *s, char c);
char				*ft_substr(char const *s, unsigned int start, size_t len);
ssize_t				ft_newatoi(const char *nptr);

#endif