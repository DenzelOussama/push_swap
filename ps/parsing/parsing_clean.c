/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_clean.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olgarh <olgarh@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 12:40:44 by olgarh            #+#    #+#             */
/*   Updated: 2026/12/12 18:25:05 by olgarh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libpushswap.h"

int	ft_compare_flag(char *flag, t_hold_list **change)
{
	int		a;
	int		i;
	char	*flags[] = {"--simple", "--complex", "--medium", "--bench",
			"--adaptive"};

	i = 0;
	a = 5;
	while (a)
	{
		if (!ft_strcmp(flag, flags[--a]))
		{
			while (flag[i])
			{
				((*change)->algo_flag)[i] = flag[i];
				i++;
			}
			(*change)->algo_flag[i] = '\0'; 
			return (1);
		}
	}
	return (0);
}
int	ft_check_flag_order(char *s1, char *s2, t_hold_list **change)
{
	char	*bench;
	int		i;

	bench = "--bench";
	i = 2;
	while (bench[i])
	{
		if (!ft_strcmp(bench, s2) || ft_strcmp(bench, s1))
			return (0);
		i++;
	}
	(*change)->is_bench = 1;
	return (1);
}

int	ft_check_flag(char **str, int *i, t_hold_list **change)
{
	while ((*i < 3) && ft_compare_flag(str[*i], change))
	{
		// print the flgs
		printf("%s\n", str[*i]);
		*i += 1;
	}
	if (*i == 3)
	{
		if (!ft_strcmp(str[1], str[2]))
			return (0);
		else if (!ft_check_flag_order(str[1], str[2], change))
			return (0);
	}
	else if (!ft_strcmp("--bench", str[1]))
	{
		(*change)->is_bench = 1;
	}
	return (1);
}
int	ft_check_number(char *str)
{
	int	i;

	i = 0;
	if (!(str[0] == '-' || (str[0] <= '9' && str[0] >= '0')))
		return (0);
	i += 1;
	while (str[i])
	{
		if (str[i] <= '9' && str[i] >= '0')
			i++;
		else
			return (0);
	}
	return (1);
}
int	ft_check_duplicate(t_stack *head, int nb)
{
	if (!head)
		return (0);
	while (head)
	{
		if (head->number == nb)
			return (1);
		head = head->next;
	}
	return (0);
}
t_hold_list	*parsing(int argc, char **argv, t_hold_list **head)
{
	int		i;
	int		j;
	ssize_t	number;
	int		countnumber;
	char	**result;

	i = 1;
	j = 0;
	countnumber = 0;
	if (!ft_check_flag(argv, &i, head))
	{
		printf("flag Error\n");
		return (NULL);
	}
	while (i < argc)
	{
		result = ft_split(argv[i], ' ');
		j = 0;
		while (result[j])
		{
			if (!ft_check_number(result[j]))
			{
				printf("ERROR:invalid param\n");
				return (NULL);
			}
			number = ft_newatoi(result[j]);
			if (2147483647 < number || number < -2147483648)
			{
				printf("a number is out of int range\n");
				return (NULL);
			}
			else
			{
				if (ft_check_duplicate((*head)->start, number))
				{
					printf("Error:duplicate found");
					return (NULL);
				}
				else
				{
					// printf("this number will be apended: %zd\n", number);
					countnumber++;
					ft_lstadd_back(&(*head)->start, ft_lstnew(number));
				}
			}
			j++;
		}
		i++;
	}
	if (countnumber < 2)
	{
		printf("only one number is not allowed\n");
		return (0);
	}
	(*head)->tail = ft_lstlast((*head)->start);
	(*head)->size = ft_lstsize((*head)->start);
	return (*head);
}

int	main(int argc, char **argv)
{
	t_hold_list *head;
	t_stack *temp_prev;
	t_hold_list *result;

	// if (argc <= 2)
	// {
	// 	printf("ERROR:add arguments\n");
	// 	return (0);
	// }
	head = malloc(sizeof(t_hold_list));
	if (!head)
		return (1);
	head->start = NULL;
	head->tail = NULL;
	head->size = 0;
	result = parsing(argc, argv, &head);
	if (!result)
		printf("an Error found , end\n");
	else
	{
		temp_prev = result->tail;
		while (result->start)
		{
			printf("using head :%d\n", result->start->number);
			result->start = result->start->next;
		}
		// using prev to print:
		printf("------------------\n");
		while (temp_prev)
		{
			printf("using prev :%d\n", temp_prev->number);
			temp_prev = temp_prev->prev;
		}
	}
	printf("is bench: %d\n", head->is_bench);
	printf("the algo chosen: %s\n", head->algo_flag);
		printf("----------PROGRAM ENDED HERE--------\n");

	return (0);
}