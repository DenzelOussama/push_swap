/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 17:25:10 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/28 17:26:45 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap_bonus.h"

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char *str;
	char *p;
	size_t i;
	size_t slen;

	if (!s)
		return (NULL);
	slen = ft_strlen((char *)s);
	if (slen <= start)
		len = 0;
	else if (len > slen - start)
		len = slen - start;
	str = (char *)malloc(sizeof(char) * (len) + 1);
	if (!str)
		return (NULL);
	p = (char *)s;
	i = 0;
	while (i < len)
	{
		str[i] = p[start + i];
		i++;
	}
	str[i] = '\0';
	return (str);
}
