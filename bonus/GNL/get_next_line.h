/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 23:46:48 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/28 16:56:17 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# include <stdlib.h>
# include <unistd.h>

typedef struct s_list
{
	char			*content;
	struct s_list	*next;
}					t_list;

char				*get_next_line(int fd);
int					read_to_list(int fd, t_list **str, size_t buffer_size);
int					has_newline(t_list *list);
t_list				*new_node(size_t buffer_size);
t_list				*ft_lstlastt(t_list *lst);
int					line_len(t_list *list);
void				free_list(t_list **str);
char				*make_line(t_list *str);
int					clean_list(t_list **lst);
char				*ft_strdup(char *str);

#endif
