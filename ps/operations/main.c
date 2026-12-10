/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 01:43:00 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/10 02:24:28 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "operations.h"

int	main(void)
{
	t_stack			a;
	t_stack			b;
	t_stack			c;
	unsigned int	counter;

	t_container f; // first check of container
					// the second check of stacksize fct
	// check if the container works or no . {my tests said everything is ok}
	f.operation.pa = 12;
	printf("%d\n", f.operation.pa);
	// the second check of the stacksize function
	// why i did not declare it as pointer basically i do not wanna work
	// on heap i just test it in the stack .
	a.next = &b;
	b.next = &c;
	c.next = &a;
	a.prev = &c;
	b.prev = &a;
	c.prev = &b;
	counter = stacksize(&a);
	printf("%d\n", counter);
	// testing tozero functions {works well :) }
	f.a = &a;
	f.b = &b;
	f.operation.rrr = 123456;
	tozero(&f);
	printf("%p\n", f.a);
	printf("%p\n", f.b);
	printf("%d\n", f.operation.rrr);
}
