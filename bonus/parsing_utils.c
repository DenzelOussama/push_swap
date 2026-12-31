/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 13:03:56 by olgarh            #+#    #+#             */
/*   Updated: 2026/12/31 11:42:55 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

int	ft_compare_flag(char *flag, t_container **change)
{
	if (!ft_strcmp(flag, "--simple"))
		(*change)->strategy = SIMPLE;
	else if (!ft_strcmp(flag, "--medium"))
		(*change)->strategy = MEDIUM;
	else if (!ft_strcmp(flag, "--complex"))
		(*change)->strategy = COMPLEX;
	else if (!ft_strcmp(flag, "--adaptive"))
		(*change)->strategy = ADAPTIVE;
	else if (!ft_strcmp(flag, "--bench"))
		(*change)->is_bench = 1;
	else
		return (0);
	return (1);
}

int	ft_check_flag(char **str, int *i, t_container **change)
{
	while (*i < 3 && str[*i] && ft_compare_flag(str[*i], change))
		*i += 1;
	if (*i == 3 && !ft_strcmp(str[1], "--bench") + !ft_strcmp(str[2],
			"--bench") != 1)
		return (0);
	return (1);
}

int	ft_check_number(char *str)
{
	int	i;

	i = 0;
	if ((str[0] == '-' && !str[1]) || (str[0] == '+' && !str[1]))
		return (0);
	if (!(str[0] == '-' || str[0] == '+' || (str[0] <= '9' && str[0] >= '0')))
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
		if (head->n == nb)
			return (1);
		head = head->next;
	}
	return (0);
}
