/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 16:38:06 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/28 16:54:33 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap_bonus.h"
#include <stdio.h>

int	main(int argc, char **argv)
{
	t_container *t = NULL;
	t_hold_list *p = NULL;

	if (!t || !p)
		return (0);
	t =NULL;
	p =NULL;
	p = parsing(argc, argv, &p);
	tozero(t);
	t->a = p->start;

	return (0);
}