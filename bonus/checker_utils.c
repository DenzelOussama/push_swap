/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 16:31:55 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/28 22:14:31 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap_bonus.h"

int	ft_check_number(char *str)
{
	int	i;

	if (!str || !str[0])
		return (0);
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
		if (head->n == nb)
			return (1);
		head = head->next;
	}
	return (0);
}

int	validate_instructions(char *line)
{
	if (!line)
		return (0);
	if (ft_strcmp(line, "sa\n") == 0 || ft_strcmp(line, "sa") == 0)
		return (1);
	else if (ft_strcmp(line, "sb\n") == 0 || ft_strcmp(line, "sb") == 0)
		return (1);
	else if (ft_strcmp(line, "ss\n") == 0 || ft_strcmp(line, "ss") == 0)
		return (1);
	else if (ft_strcmp(line, "pa\n") == 0 || ft_strcmp(line, "pa") == 0)
		return (1);
	else if (ft_strcmp(line, "pb\n") == 0 || ft_strcmp(line, "pb") == 0)
		return (1);
	else if (ft_strcmp(line, "ra\n") == 0 || ft_strcmp(line, "ra") == 0)
		return (1);
	else if (ft_strcmp(line, "rb\n") == 0 || ft_strcmp(line, "rb") == 0)
		return (1);
	else if (ft_strcmp(line, "rr\n") == 0 || ft_strcmp(line, "rr") == 0)
		return (1);
	else if (ft_strcmp(line, "rra\n") == 0 || ft_strcmp(line, "rra") == 0)
		return (1);
	else if (ft_strcmp(line, "rrb\n") == 0 || ft_strcmp(line, "rrb") == 0)
		return (1);
	else if (ft_strcmp(line, "rrr\n") == 0 || ft_strcmp(line, "rrr") == 0)
		return (1);
	return (0);
}

void	ft_init(t_hold_list **head)
{
	(*head)->start = NULL;
	(*head)->tail = NULL;
	(*head)->size = 0;
}
