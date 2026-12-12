/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstadd_back.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olgarh <olgarh@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 03:17:18 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/12 15:48:40 by olgarh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libpushswap.h"

void	ft_lstadd_back(t_stack **lst, t_stack *new)
{
	if (!lst || !new)
		return ;
	if (*lst == NULL)
	{
		*lst = new;
		return ;
	}
	// this order is important because if we do the opposite,
		// which is  ft_lstlast(*lst)->next = new; first,
		// lstlast will go till the new node which will be an infinite loop
	new->prev = ft_lstlast(*lst);
	ft_lstlast(*lst)->next = new;
	// new->prev = ft_lstlast(*lst); 
}
