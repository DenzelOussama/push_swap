/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   chunk.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 11:59:30 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/21 12:03:27 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

int chunk(t_container *t)
{
    int i;
    int index[];
    
    t_stack *current;
    i = 0;
    current = t->a;
    while (t->a != current)
    {
        index[i] = t->a->n;
        i++;
        t->a = t->a->next;
    }
}