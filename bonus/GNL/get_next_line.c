/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 18:34:47 by kbaaalla          #+#    #+#             */
/*   Updated: 2027/01/01 17:27:52 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

int	line_len(t_list *list)
{
	int		i;
	char	*content;
	int		len;

	len = 0;
	while (list)
	{
		content = list->content;
		i = 0;
		while (content && content[i])
		{
			len++;
			if (content[i++] == '\n')
				return (len);
		}
		list = list->next;
	}
	return (len);
}

int	has_newline(t_list *list)
{
	int		i;
	char	*c;

	while (list != NULL)
	{
		c = list->content;
		i = 0;
		while (c[i] != '\0')
		{
			if (c[i] == '\n')
				return (1);
			else
				i++;
		}
		list = list->next;
	}
	return (0);
}

t_list	*new_node(size_t buffer_size)
{
	t_list	*node;

	node = malloc(sizeof(t_list));
	if (!node)
		return (NULL);
	node->content = malloc(sizeof(char) * (buffer_size + 1));
	if (!node->content)
		return (free(node), NULL);
	node->next = NULL;
	return (node);
}

int	read_to_list(int fd, t_list **str, size_t buffer_size)
{
	t_list	*last;
	t_list	*node;
	ssize_t	r;

	last = ft_lstlastt(*str);
	while (!has_newline(last))
	{
		node = new_node(buffer_size);
		if (!node)
			return (0);
		r = read(fd, node->content, buffer_size);
		if (r <= 0)
			return (free(node->content), free(node), r == 0);
		node->content[r] = '\0';
		if (last)
			last->next = node;
		else
			*str = node;
		last = node;
	}
	return (1);
}

char	*get_next_line(int fd)
{
	static t_list	*str;
	char			*line;
	size_t			buffer_size;

	if (fd == -1)
		free_list(&str);
	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	buffer_size = (size_t)BUFFER_SIZE;
	if (!read_to_list(fd, &str, buffer_size))
		return (free_list(&str), NULL);
	if (!str)
		return (NULL);
	line = make_line(str);
	if (!line)
		return (free_list(&str), NULL);
	if (!clean_list(&str))
		return (free(line), NULL);
	return (line);
}
