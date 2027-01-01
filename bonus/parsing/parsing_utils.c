/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 13:03:56 by olgarh            #+#    #+#             */
/*   Updated: 2027/01/01 12:38:59 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap_bonus.h"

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
