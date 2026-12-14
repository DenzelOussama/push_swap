/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   libpushswap.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olgarh <olgarh@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 10:24:29 by olgarh            #+#    #+#             */
/*   Updated: 2026/12/14 17:30:59 by olgarh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LIBPUSHSWAP_H
# define LIBPUSHSWAP_H
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

typedef struct s_list
{
	struct s_list	*next;
	int				number;
	struct s_list	*prev;
}					t_stack;

typedef struct s_hold_list
{
	t_stack			*start;
	char			*algo_flag;
	int				is_bench;
	size_t			size;
	t_stack			*tail;
}					t_hold_list;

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

#endif