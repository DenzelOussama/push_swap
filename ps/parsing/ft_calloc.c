/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olgarh <olgarh@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 14:46:28 by olgarh            #+#    #+#             */
/*   Updated: 2026/12/14 15:05:32 by olgarh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libpushswap.h"

static void	ft_bzero(void *s, size_t n)
{
	unsigned char	*p;
	size_t			i;

	i = 0;
	p = (unsigned char *)s;
	while (i < n)
	{
		p[i] = '\0';
		i++;
	}
	return ;
}
void	*ft_calloc(size_t nmemb, size_t size)
{
	void *p;
	size_t count;

	if (nmemb != 0 && (size > ((size_t)-1) / nmemb))
		return (NULL);
	count = size * nmemb;
	p = malloc(count);
	if (!p)
		return (NULL);
	ft_bzero(p, count);
	return (p);
}