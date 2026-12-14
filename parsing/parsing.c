/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olgarh <olgarh@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 12:40:44 by olgarh            #+#    #+#             */
/*   Updated: 2026/12/14 17:29:29 by olgarh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libpushswap.h"

static void	ft_fill_flags(char **flags)
{
	flags[0] = "--simple";
	flags[1] = "--complex";
	flags[2] = "--medium";
	flags[3] = "--bench";
	flags[4] = "--adaptive";
}

int	ft_compare_flag(char *flag, t_hold_list **change)
{
	int		a;
	int		i;
	char	*flags[5];

	ft_fill_flags(flags);
	i = 0;
	a = 5;
	while (a)
	{
		if (!ft_strcmp(flag, flags[--a]))
		{
			while (flag[i] && a != 3)
			{
				((*change)->algo_flag)[i] = flag[i];
				i++;
			}
			(*change)->algo_flag[i] = '\0';
			return (1);
		}
	}
	return (0);
}

int	ft_check_flag_order(char *s1, char *s2, t_hold_list **change)
{
	if (ft_strcmp("--bench", s1) || !ft_strcmp("--bench", s2))
		return (0);
	(*change)->is_bench = 1;
	return (1);
}

int	ft_check_flag(char **str, int *i, t_hold_list **change)
{
	while ((*i < 3) && ft_compare_flag(str[*i], change))
		*i += 1;
	if (*i == 3)
	{
		if (!ft_strcmp(str[1], str[2]))
			return (0);
		else if (!ft_check_flag_order(str[1], str[2], change))
			return (0);
	}
	else if (!ft_strcmp("--bench", str[1]))
		(*change)->is_bench = 1;
	return (1);
}

int	ft_check_number(char *str)
{
	int	i;

	i = 0;
	if (str[0] == '-' && !str[1])
		return (0);
	if (!(str[0] == '-' || (str[0] <= '9' && str[0] >= '0')))
		return (0);
	i += 1;
	while (str[i])
	{
		if (str[i] <= '9' && str[i] >= '0')
			i++;
		else
			return (0);
	}
	return (1);
}

int	ft_check_duplicate(t_stack *head, int nb)
{
	if (!head)
		return (0);
	while (head)
	{
		if (head->number == nb)
			return (1);
		head = head->next;
	}
	return (0);
}

static void	ft_normalize_spaces(char *s)
{
	int	i;

	i = 0;
	while (s[i])
	{
		if (s[i] == '\t' || s[i] == '\n' || s[i] == '\v' || s[i] == '\f'
			|| s[i] == '\r')
			s[i] = ' ';
		i++;
	}
}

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

	if (!ft_check_number(token))
		return (0);
	number = ft_newatoi(token);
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

	ft_normalize_spaces(arg);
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
	if (count < 2)
		return (NULL);
	(*head)->tail = ft_lstlast((*head)->start);
	(*head)->size = ft_lstsize((*head)->start);
	return (*head);
}
