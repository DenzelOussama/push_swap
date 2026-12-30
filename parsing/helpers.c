/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helpers.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olgarh <olgarh@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 12:11:19 by olgarh            #+#    #+#             */
/*   Updated: 2026/12/30 12:11:21 by olgarh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap_bonus.h"

void	execute_instructions(t_container *t, char *line)
{
	size_t	len;

	if (!t || !line)
		return ;
	len = ft_strlen(line);
	if (len > 0 && line[len - 1] == '\n')
		line[len - 1] = '\0';
	if (ft_strcmp(line, "sa") == 0 || ft_strcmp(line, "sb") == 0
		|| ft_strcmp(line, "ss") == 0)
		swap_operation(t, line);
	else if (ft_strcmp(line, "pa") == 0 || ft_strcmp(line, "pb") == 0)
		push_operation(t, line);
	else if (ft_strcmp(line, "ra") == 0 || ft_strcmp(line, "rb") == 0
		|| ft_strcmp(line, "rr") == 0)
		rotate_operation(t, line);
	else if (ft_strcmp(line, "rra") == 0 || ft_strcmp(line, "rrb") == 0
		|| ft_strcmp(line, "rrr") == 0)
		reverse_rotate_operation(t, line);
}

unsigned int	ft_lstsize(t_stack *lst)
{
	unsigned int	count;

	count = 0;
	while (lst != NULL)
	{
		count++;
		lst = lst->next;
	}
	return (count);
}

int	ft_strcmp(char *s1, char *s2)
{
	if (!s1 || !s2)
		return (-1);
	while ((*s1 && *s2) && (unsigned char)*s1 == (unsigned char)*s2)
	{
		s1++;
		s2++;
	}
	return ((unsigned char)*s1 - (unsigned char)*s2);
}

size_t	ft_strlen(char *str)
{
	size_t	i;

	i = 0;
	if (!str)
		return (0);
	while (str[i])
		i++;
	return (i);
}

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*str;
	char	*p;
	size_t	i;
	size_t	slen;

	if (!s)
		return (NULL);
	slen = ft_strlen((char *)s);
	if (slen <= start)
		len = 0;
	else if (len > slen - start)
		len = slen - start;
	str = (char *)malloc(sizeof(char) * (len) + 1);
	if (!str)
		return (NULL);
	p = (char *)s;
	i = 0;
	while (i < len)
	{
		str[i] = p[start + i];
		i++;
	}
	str[i] = '\0';
	return (str);
}
