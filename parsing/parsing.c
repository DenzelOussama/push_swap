/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olgarh <olgarh@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/29 10:58:57 by olgarh            #+#    #+#             */
/*   Updated: 2026/12/30 14:29:05 by olgarh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"
#include "stdio.h"

static void	ft_free_split(char **split)
{
	int	i;

	i = 0;
	while (split[i])
	{
		free(split[i]);
		i++;
	}
	free(split);
}
static int	ft_add_number(char *number, t_container **head, int *count)
{
	ssize_t	value;
	t_stack	*node;

	if (!ft_check_number(number))
		return (0);
	value = ft_newatoi(number);
	if (value > 2147483647 || value < -2147483648)
		return (0);
	if (ft_check_duplicate((*head)->a, value))
		return (0);
	node = ft_lstnew(value);
	if (!node)
		return (0);
	ft_lstadd_back(&(*head)->a, node);
	(*count)++;
	return (1);
}
static int	ft_parse_arg(char *arg, t_container **head, int *count)
{
	char	**result;
	int		j;

	result = ft_split(arg, ' ');
	if (!result)
		return (0);
	if (!result[0])
	{
		ft_free_split(result);
		return (0);
	}
	j = 0;
	while (result[j])
	{
		if (!ft_add_number(result[j], head, count))
		{
			ft_free_split(result);
			return (0);
		}
		j++;
	}
	ft_free_split(result);
	return (1);
}
t_container	*parsing(int argc, char **argv, t_container **head)
{
	int	i;
	int	count;

	i = 1;
	count = 0;
	if (!ft_check_flag(argv, &i, head))
		return (NULL);
	while (i < argc)
	{
		if (!ft_parse_arg(argv[i], head, &count))
			return (NULL);
		i++;
	}
	if (count < 1)
		return (NULL);
	(*head)->size = ft_lstsize((*head)->a);
	return (*head);
}