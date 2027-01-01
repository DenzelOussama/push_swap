/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 16:31:19 by kbaaalla          #+#    #+#             */
/*   Updated: 2027/01/01 12:42:57 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../GNL/get_next_line.h"
#include "../push_swap_bonus.h"

void	execute_instructions(t_container *t, char *line)
{
	size_t	len;

	if (!t || !line)
		return ;
	len = ft_strlen(line);
	if (len > 0 && line[len - 1] == '\n')
		line[len - 1] = '\0';
	if (ft_strcmp(line, "sa") == 0 || ft_strcmp(line, "sb") == 0
		|| ft_strcmp(line, "ss") == 0)
		swap_operation(t, line);
	else if (ft_strcmp(line, "pa") == 0 || ft_strcmp(line, "pb") == 0)
		push_operation(t, line);
	else if (ft_strcmp(line, "ra") == 0 || ft_strcmp(line, "rb") == 0
		|| ft_strcmp(line, "rr") == 0)
		rotate_operation(t, line);
	else if (ft_strcmp(line, "rra") == 0 || ft_strcmp(line, "rrb") == 0
		|| ft_strcmp(line, "rrr") == 0)
		reverse_rotate_operation(t, line);
}

int	validate_instructions(char *line)
{
	if (!line)
		return (0);
	if (ft_strcmp(line, "sa\n") == 0 || ft_strcmp(line, "sa") == 0)
		return (1);
	else if (ft_strcmp(line, "sb\n") == 0 || ft_strcmp(line, "sb") == 0)
		return (1);
	else if (ft_strcmp(line, "ss\n") == 0 || ft_strcmp(line, "ss") == 0)
		return (1);
	else if (ft_strcmp(line, "pa\n") == 0 || ft_strcmp(line, "pa") == 0)
		return (1);
	else if (ft_strcmp(line, "pb\n") == 0 || ft_strcmp(line, "pb") == 0)
		return (1);
	else if (ft_strcmp(line, "ra\n") == 0 || ft_strcmp(line, "ra") == 0)
		return (1);
	else if (ft_strcmp(line, "rb\n") == 0 || ft_strcmp(line, "rb") == 0)
		return (1);
	else if (ft_strcmp(line, "rr\n") == 0 || ft_strcmp(line, "rr") == 0)
		return (1);
	else if (ft_strcmp(line, "rra\n") == 0 || ft_strcmp(line, "rra") == 0)
		return (1);
	else if (ft_strcmp(line, "rrb\n") == 0 || ft_strcmp(line, "rrb") == 0)
		return (1);
	else if (ft_strcmp(line, "rrr\n") == 0 || ft_strcmp(line, "rrr") == 0)
		return (1);
	return (0);
}

void	ft_pars_init(t_container *c)
{
	c->a = NULL;
	c->b = NULL;
	c->strategy = ADAPTIVE;
	c->is_bench = 0;
	c->size = 0;
	c->disorder = 0;
	c->complexity = NULL;
	c->operation = (t_op){0};
}

int	checker(t_container *t)
{
	char	*line;

	line = get_next_line(0);
	while (line)
	{
		if (validate_instructions(line) == 0)
		{
			write(2, "Error\n", 6);
			free(line);
			return (0);
		}
		execute_instructions(t, line);
		free(line);
		line = get_next_line(0);
	}
	return (1);
}
