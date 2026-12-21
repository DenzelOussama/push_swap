6/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   chunk.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 11:59:30 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/21 18:21:27 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static unsigned int   sizeofstack(t_stack *lst)
{
    unsigned int    count;
    t_stack            *first;

    if (!lst)
        return (0);
    first = lst;
    count = 0;
    while (lst->next != first)
    {
        count++;
        lst = lst->next;
    }
    return (count + 1);
}

int chunk(t_container *t , int chunk_size)
{
    int chunk;
    int size;
    
    first = t->a;
    chunk = chunk_size - 1 ;
    size = sizeofstack(t->a);
    while(t->a != first)
    {
        
    }
}