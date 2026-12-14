/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 01:43:00 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/13 16:40:08 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "operations.h"

int	main(void)
{
	t_stack			a;
	t_stack			b;
	t_stack			c;
	t_stack			*head;
	unsigned int	counter;

	t_container f; // first check of container
					// the second check of stacksize fct
	// check if the container works or no . {my tests said everything is ok}
	f.operation.sa = 12;
	printf("the value of sa (after initialization) is : %d\n", f.operation.sa);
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
	printf("the size of stack is : %d\n", counter);
	// testing tozero functions {works well :) }
	f.a = &a;
	f.b = &b;
	f.operation.rrr = 123456;
	tozero(&f);
	printf("the adress of stack a is : %p\n", f.a);
	printf("the adress of stack b is : %p\n", f.b);
	printf("the value of rrr is (after initialization): %d\n", f.operation.rrr);
	// function that return the last node , the NULL case checked went well .
	head = &a;
	printf("the adress of the last node is : %p\n", stacklast(head));
    /*that's the swap test of swap() */
    t_stack *x;
	t_stack y;
	t_stack z;

	x = &a;
	x->next = &y;
	y.next = &z;
	z.next = x;

	x->prev = &z;
	y.prev = x;
	z.prev = &y;

	x->n = 12;
	y.n = 13;
	z.n = 14;

    printf("----------before swap------------\n");
    printf("thats the value of stack x : %d\n", x->n);
    printf("thats the value of stack y : %d\n", y.n);
    printf("thats the value of stack z : %d\n", z.n);
    int ret = swap(x);
    printf("----------after swap------------\n");
    printf("thats the value of stack x : %d\n", x->n);
    printf("thats the value of stack y : %d\n", y.n);
    printf("thats the value of stack z : %d\n", z.n);
    printf("----------return value------------\n");
    printf("-------------- %d ------------------\n",ret);
    
    /* sa operation checker */
    f.a = x;
    sa(&f);
	/* ss checker */
	t_stack o;
	t_stack p;
	t_stack l;
	t_container	T;
	
	o.next = &p;
    p.next = &l;
    l.next = &o;
    o.prev = &l;
    p.prev = &o;
    l.prev = &p;// all operations
    o.n = 100;
    p.n = 200;
    l.n = 300;
	T.a = x;
	T.b = &o;
	// operations 
	sa(&T);
	sb(&T);
	ss(&T);
	pa(&T);
	pb(&T);
	printf("----------after push stack a------------\n");
	t_stack *current;
	t_stack *save;

	current = T.a;
	if (current)
	{
    	save = current;
    	printf(" value : %d\n", current->n);
   	 	current = current->next;
    	while (current != save)
    	{
        	printf(" value : %d\n", current->n);
       	 	current = current->next;
    	}
	}
	printf("----------after push stack b------------\n");
	current = T.b;
	if (current)
	{
    	save = current;
    	printf(" value : %d\n", current->n);
   	 	current = current->next;
    	while (current != save)
    	{
        	printf(" value : %d\n", current->n);
       	 	current = current->next;
    	}
	}
	
	
}
