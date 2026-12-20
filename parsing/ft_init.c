/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_init.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olgarh <olgarh@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 17:19:59 by olgarh            #+#    #+#             */
/*   Updated: 2026/12/20 17:15:54 by olgarh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	ft_init(t_hold_list **head)
{
	(*head)->start = NULL;
	(*head)->tail = NULL;
	(*head)->size = 0;
	(*head)->algo_flag = ft_calloc(11, 1);
	(*head)->is_bench = 0;
}