/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 09:37:55 by kbaaalla          #+#    #+#             */
/*   Updated: 2027/01/01 17:37:08 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../push_swap.h"

void	adaptive(t_container **c)
{
	if (!c || !*c)
		return ;
	if ((*c)->disorder < 0.20)
	{
		(*c)->complexity = "O(n²)";
		simple_algo(*c);
	}
	else if ((*c)->disorder >= 0.20 && (*c)->disorder < 0.50)
	{
		(*c)->complexity = "O(n√n)";
		medium_algo(*c);
	}
	else if ((*c)->disorder >= 0.50)
	{
		(*c)->complexity = "O(n log n)";
		complex_algo(*c);
	}
}
