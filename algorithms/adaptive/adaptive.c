/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olgarh <olgarh@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 09:37:55 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/29 00:46:32 by olgarh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../ft_printf/ft_printf.h"
#include "../../push_swap.h"

t_stack	*adaptive(t_hold_list **t, t_container **p)
{
	t_stack *s;
	if (!t || !p)
		s = NULL ;
	if ((*t)->disorder < 0.20)
	{
		(*t)->complexity = "O(n²)";
		s = simple_algo(t, p);
	}
	else if ((*t)->disorder >= 0.20 && (*t)->disorder < 0.50)
	{
		(*t)->complexity = "O(n√n)";
		medium_algo(*t, *p);
	}
	else if ((*t)->disorder >= 0.50)
	{
		(*t)->complexity = "O(n log n)";
		s = complex_algo(p, t);
	}
	return (s);
}