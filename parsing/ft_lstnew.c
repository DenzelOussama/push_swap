/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstnew.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 10:24:50 by olgarh            #+#    #+#             */
/*   Updated: 2026/12/22 10:25:42 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

t_stack	*ft_lstnew(int nb)
{
	t_stack	*new_node;
	static int index;
	new_node = malloc(sizeof(t_stack));
	if (!new_node)
		return (NULL);
	new_node->n = nb;
	new_node->position = index++;
	new_node->next = NULL;
	new_node->prev = NULL;
	return (new_node);
}
