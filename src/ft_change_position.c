/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_change_position.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 21:53:34 by olgarh            #+#    #+#             */
/*   Updated: 2026/12/25 22:20:58 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void ft_change_position(t_stack *stack)
{
    int i = 0;
    if (!stack)
        return;
    while(stack)
    {
        stack->position = i;
        i++;
        stack = stack->next;
    }
}