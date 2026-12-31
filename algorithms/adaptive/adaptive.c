/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olgarh <olgarh@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 09:37:55 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/31 00:13:06 by olgarh           ###   ########.fr       */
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
