/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 16:38:06 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/28 13:22:30 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap_bonus.h"
#include <stdio.h>

int	main(int argc, char **argv)
{
	t_container *t;
	t_hold_list *p;

	if (!t || !p)
		return (0);
	p = parsing(argc, argv, t);
	tozero(t);
	t = p->start;

	return (0);
}