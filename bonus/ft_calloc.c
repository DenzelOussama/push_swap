/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 18:58:23 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/28 22:14:13 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap_bonus.h"

void	*ft_calloc(size_t nmemb, size_t size)
{
	void	*p;
	size_t	count;

	if (nmemb != 0 && (size > ((size_t)-1) / nmemb))
		return (NULL);
	count = size * nmemb;
	p = malloc(count);
	if (!p)
		return (NULL);
	ft_bzero(p, count);
	return (p);
}
