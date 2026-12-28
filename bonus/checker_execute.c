/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_execute.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 16:31:58 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/28 16:46:11 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap_bonus.h"

void execute_instructions(t_container *t, char *line)
{
    size_t len;
    if(!t || !line)
        return ;
    len = ft_strlen(line);
    if(len > 0 && line[len - 1] == '\n')
        line[len - 1] = '\0';
    if(ft_strcmp(line,"sa") == 0 || ft_strcmp(line,"sb") == 0 || ft_strcmp(line,"ss") == 0)
        swap_operation(t,line);
    else if(ft_strcmp(line,"pa") == 0 || ft_strcmp(line,"pb") == 0)
        push_operation(t,line);
    else if(ft_strcmp(line,"ra") == 0 || ft_strcmp(line,"rb") == 0 || ft_strcmp(line,"rr") == 0)
        rotate_operation(t,line);
    else if(ft_strcmp(line,"rra") == 0 || ft_strcmp(line,"rrb") == 0 || ft_strcmp(line,"rrr") == 0)
        reverse_rotate_operation(t,line);
}