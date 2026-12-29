/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 16:31:19 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/28 19:35:53 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "GNL/get_next_line.h"
#include "push_swap_bonus.h"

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

static int	ft_add_token(char *token, t_hold_list **head, int *count)
{
	ssize_t	number;
	t_stack	*node;

	if (!head || !*head || !token || !count)
		return (0);
	if (!ft_check_number(token))
		return (0);
	number = ft_atoi(token);
	if (number > 2147483647 || number < -2147483648)
		return (0);
	if (ft_check_duplicate((*head)->start, number))
		return (0);
	node = ft_lstnew(number);
	if (!node)
		return (0);
	ft_lstadd_back(&(*head)->start, node);
	(*count)++;
	return (1);
}

static int	ft_parse_arg(char *arg, t_hold_list **head, int *count)
{
	char	**result;
	int		j;

	if (!arg || !head || !*head || !count)
		return (0);
	result = ft_split(arg, ' ');
	if (!result)
		return (0);
	if (!result[0])
		return (ft_free_split(result), 0);
	j = 0;
	while (result[j])
	{
		if (!ft_add_token(result[j], head, count))
		{
			ft_free_split(result);
			return (0);
		}
		j++;
	}
	ft_free_split(result);
	return (1);
}

t_hold_list	*parsing(int argc, char **argv, t_hold_list **head)
{
	int	i;
	int	count;

	if (!argv || !head || !*head)
		return (NULL);
	i = 1;
	count = 0;
	while (i < argc)
	{
		if (!ft_parse_arg(argv[i], head, &count))
			return (NULL);
		i++;
	}
	if (count < 1)
		return (NULL);
	(*head)->tail = ft_lstlast((*head)->start);
	(*head)->size = ft_lstsize((*head)->start);
	return (*head);
}

int	checker(t_container *t)
{
	char	*line;

	line = get_next_line(0);
	while (line)
	{
		if (validate_instructions(line) == 0)
		{
			write(2, "Error\n", 6);
			free(line);
			return (0);
		}
		execute_instructions(t, line);
		free(line);
		line = get_next_line(0);
	}
	return (1);
}
