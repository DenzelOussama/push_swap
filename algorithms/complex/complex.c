/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olgarh <olgarh@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 13:02:53 by olgarh            #+#    #+#             */
/*   Updated: 2026/12/26 21:59:16 by olgarh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../push_swap.h"

// 1. Convert all numbers into sorted indexes (0 to n-1).
// 2. Start with bit position 0 (rightmost bit).
// 3. Check the top element of stack A.
// 4. If its current bit is 0, execute pb.
// 5. If its current bit is 1, execute ra.
// 6. Repeat steps 3–5 until all elements have been processed.
// 7. Execute pa until stack B is empty.
// 8. Move to the next bit position.
// 9. Repeat until all bits have been processed.
// 10. Stack A is now sorted.

void	complex_algo(t_container **p)
{
	t_stack *temp = (*p)->a;
	assign_rank(temp);
	while ((*p)->a)
	{
		printf("%d\n", (*p)->a->position);
		(*p)->a = (*p)->a->next;
	}
}