/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olgarh <olgarh@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 09:37:55 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/27 22:05:06 by olgarh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../push_swap.h"
#include "../../ft_printf/ft_printf.h"

void adaptive(t_hold_list **t, t_container **p)
{
    if(!t || !p)
        return ;
    if((*t)->disorder < 0.20 )
    {
        (*t)->complexity = "O(n²)";   
        simple_algo(t,p);
    }
    else if((*t)->disorder >= 0.20 && (*t)->disorder < 0.50)
    { 
        (*t)->complexity = "O(n√n)";
        medium_algo(*t,*p);
    }  
    else if((*t)->disorder >= 0.50)
    {
        (*t)->complexity = "O(n log n)";
        complex_algo(p,t);
    }
}