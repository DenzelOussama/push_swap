/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_bench.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 18:21:30 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/26 19:28:03 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"
#include "../ft_printf/ft_printf.h"

static int total_operations(t_op *op)
{
    int total;
    
    if(!op)
        return(0);
    total = op->pa + op->pb + op->sa + op->ss + op->sb + op->rr + op->rb + op->ra + op->rra + op->rrb + op->rrr;
    return(total);
}

static char *strategy_name(t_hold_list *t)
{
    if(!t || !t->algo_flag)
        return(NULL);
    if(ft_strcmp(t->algo_flag,"--simple") == 0)
        return ("simple");
    else if(ft_strcmp(t->algo_flag,"--medium") == 0)
        return ("medium");
    else if(ft_strcmp(t->algo_flag,"--complex") == 0)
        return("complex");
    else if (ft_strcmp(t->algo_flag , "--adaptive") == 0)
        return ("adaptive");
    return(NULL);
}

static char *flag_checker(t_hold_list *t)
{
    if(!t || !t->algo_flag)
        return(NULL);
    if(ft_strcmp(t->algo_flag,"--simple") == 0)
        return ("O(n²)");
    else if(ft_strcmp(t->algo_flag,"--medium") == 0)
        return ("O(n√n)");
    else if(ft_strcmp(t->algo_flag,"--complex") == 0)
        return("O(n log n)");
    else if (ft_strcmp(t->algo_flag , "--adaptive") == 0)
        return ("O(n√n)");
    return(NULL);
}

void print_bench(t_hold_list *t, t_container *c)
{
    double disorder;
    int total;
    char *name;
    char *complexity;

    if(!t || !t->start || !c )
        return ;
    disorder = compute_disorder(t->start);
    total = total_operations(&c->operation);
    name = strategy_name(t);
    complexity = flag_checker(t);
    if(!name || !complexity)
        return ;
    ft_printf(2,"[bench] disorder: %f%%\n",disorder * 100.00);
    ft_printf(2,"[bench] strategy: %s (%s)\n",name,complexity);
    ft_printf(2,"[bench] total_ops: %d\n",total);
    ft_printf(2,"[bench] sa: %d sb: %d ss: %d pa: %d pb: %d\n",c->operation.sa,c->operation.sb,c->operation.ss,c->operation.pa,c->operation.pb);
    ft_printf(2,"[bench] ra: %d rb: %d rr: %d rra: %d rrb: %d rrr: %d\n",c->operation.ra,c->operation.rb,c->operation.rr,c->operation.rra,c->operation.rrb,c->operation.rrr);
    
}
