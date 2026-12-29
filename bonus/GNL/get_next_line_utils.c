/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 18:34:43 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/28 16:56:05 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

void	free_list(t_list **str)
{
	t_list	*save;
	t_list	*temp;

	save = *str;
	while (save)
	{
		temp = save->next;
		free(save->content);
		free(save);
		save = temp;
	}
	*str = NULL;
}

char	*make_line(t_list *str)
{
	char	*line;
	int		cw;
	int		cr;

	line = malloc(sizeof(char) * (line_len(str) + 1));
	if (!line)
		return (NULL);
	cw = 0;
	while (str != NULL)
	{
		cr = 0;
		while (str->content[cr] != '\n' && str->content[cr] != '\0')
		{
			line[cw] = str->content[cr];
			cw++;
			cr++;
		}
		if (str->content[cr] == '\n')
		{
			line[cw++] = '\n';
			break ;
		}
		str = str->next;
	}
	return (line[cw] = '\0', line);
}

t_list	*ft_lstlastt(t_list *lst)
{
	if (!lst)
		return (NULL);
	while (lst->next != NULL)
		lst = lst->next;
	return (lst);
}

char	*ft_strdup(char *str)
{
	char	*arr;
	int		i;

	if (!str)
		return (NULL);
	i = 0;
	while (str[i])
		i++;
	arr = malloc(sizeof(char) * i + 1);
	if (!arr)
		return (NULL);
	i = 0;
	while (str[i])
	{
		arr[i] = str[i];
		i++;
	}
	arr[i] = '\0';
	return (arr);
}

int	clean_list(t_list **str)
{
	t_list	*last;
	int		i;
	char	*rest;
	t_list	*new;

	if (!str || !*str)
		return (1);
	last = ft_lstlastt(*str);
	i = 0;
	while (last->content[i] != '\n' && last->content[i] != '\0')
		i++;
	if (last->content[i] == '\0' || last->content[i + 1] == '\0')
		return (free_list(str), 1);
	rest = ft_strdup(last->content + (i + 1));
	if (!rest)
		return (free_list(str), 0);
	new = malloc(sizeof(t_list));
	if (!new)
		return (free(rest), free_list(str), 0);
	new->content = rest;
	new->next = NULL;
	free_list(str);
	*str = new;
	return (1);
}
