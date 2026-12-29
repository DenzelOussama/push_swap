/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helpers1.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/29 19:02:43 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/29 19:05:29 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap_bonus.h"

ssize_t	ft_atoi(const char *nptr)
{
	int		sign;
	ssize_t	result;

	result = 0;
	sign = 1;
	while ((*nptr >= 9 && *nptr <= 13) || *nptr == 32)
		nptr++;
	if (*nptr == '-' || *nptr == '+')
	{
		if (*nptr == '-')
			sign = -1;
		nptr++;
	}
	while (*nptr >= '0' && *nptr <= '9')
	{
		result = result * 10 + (*nptr - '0');
		if (sign == 1 && result > 2147483647)
			return (2147483649L);
		if (sign == -1 && result > 2147483648L)
			return (-2147483649L);
		nptr++;
	}
	return (result * sign);
}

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

void	ft_lstadd_back(t_stack **lst, t_stack *new)
{
	t_stack	*last;

	if (!lst || !new)
		return ;
	if (*lst == NULL)
	{
		*lst = new;
		return ;
	}
	last = ft_lstlast(*lst);
	last->next = new;
	new->prev = last;
}

t_stack	*ft_lstlast(t_stack *lst)
{
	if (!lst)
		return (NULL);
	while (lst->next)
		lst = lst->next;
	return (lst);
}

t_stack	*ft_lstnew(int nb)
{
	t_stack	*new_node;

	new_node = malloc(sizeof(t_stack));
	if (!new_node)
		return (NULL);
	new_node->n = nb;
	new_node->next = NULL;
	new_node->prev = NULL;
	return (new_node);
}
