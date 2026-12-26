/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rank.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 10:35:27 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/25 22:21:01 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void assign_rank(t_stack *stack)
{
    t_stack *compare;
    t_stack *current;

    current = stack;
    
    while(current)
    {
        current->position = 0;
        compare = stack;
        while(compare)
        {
            if(compare->n < current->n)
                current->position++;
            compare = compare->next;
        }
        current = current->next;
    }
}
