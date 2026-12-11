/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   libpushswap.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 03:14:02 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/11 03:14:18 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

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
}					t_list;

int					ft_atoi(const char *str);
t_list				*ft_lstnew(int nb);
t_list				*ft_lstlast(t_list *lst);
unsigned int		ft_lstsize(t_list *lst);
void				ft_lstadd_back(t_list **lst, t_list *new);
int					parsing(int argc, char **argv, t_list **lst);
int					ft_strcmp(char *s1, char *s2);
char				**ft_split(char const *s, char c);
char				*ft_substr(char const *s, unsigned int start, size_t len);
ssize_t				ft_newatoi(const char *nptr);

#endif
