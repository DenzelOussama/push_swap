/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olgarh <olgarh@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 12:40:44 by olgarh            #+#    #+#             */
/*   Updated: 2026/12/11 19:43:50 by olgarh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libpushswap.h"

int	ft_check_number(char *str, int *count)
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
	(*count)++;
	return (1);
}

// adaptive simple bench complex meduim
int	ft_compare_flag(char *flag)
{
	int		a;
	char	*flags[] = {"--simple", "--complex", "--medium", "--bench",
			"--adaptive"};

	a = 5;
	while (a)
	{
		if (!ft_strcmp(flag, flags[--a]))
			return (1);
	}
	return (0);
}
int	ft_check_flag_order(char *s1, char *s2)
{
	char	*bench;
	int		i;

	// later, no need to check str1 and 2,
	// since you already checked if we the two flags match,
	// just check if the first one is bench
	bench = "--bench";
	i = 2;
	while (bench[i])
	{
		if (bench[i] != s1[i] || bench[i] == s2[i])
			return (0);
		i++;
	}
	return (1);
}

int	ft_check_flag(char **str, int *i)
{
	// kan compariw hed 3 hit in max flags case first number aykon f index 3
	while ((*i < 3) && ft_compare_flag(str[*i]))
	{
		// print the flgs
		// printf("%s\n", str[*i]);
		*i += 1;
	}
	if (*i == 3)
	{
		if (!ft_strcmp(str[1], str[2]))
			return (0);
		else if (!ft_check_flag_order(str[1], str[2]))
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
int	parsing(int argc, char **argv, t_stack **head)
{
	int		i;
	int		j;
	ssize_t	number;
	int		countnumber;
	char	**result;
	t_hold_list *output;
	
	//"78347 583453 57" 3984076 34 3463 6
	i = 1;
	j = 0;
	countnumber = 0;
	if (!ft_check_flag(argv, &i))
	{
		printf("flag Error");
		return (0);
	}
	// i hna wslt l first number, or first parameter after the flags
	// printf("%d", i);
	while (i < argc)
	{
		result = ft_split(argv[i], ' ');
		// ./a.out 5 7 1"352 235 2 " 8687 686 69
		//[[5],NULL]
		//[[7],NULL]
		//[[1],NULL]
		// [[352],[235],[2],NULL]
		j = 0;
		while (result[j])
		{
			if (!ft_check_number(result[j], &countnumber))
			{
				printf("ERROR:invalid param\n");
				return (0);
			}
			number = ft_newatoi(result[j]);
			/* handle overflow,
				if number (out of bound int max/int min) == error */
			if (2147483647 < number || number < -2147483648)
				return (0);
			else
			{
				if (ft_check_duplicate(*head, number))
				{
					printf("Error:duplicate found");
					return (0);
				}
				else
					ft_lstadd_back(head, ft_lstnew(number)); // add to the stack
			}
			// atoi here
			// ten add to the linked list, since i
			// ft_lstadd_back()
			// printf("%s\n", result[j]);
			j++;
		}
		i++;
	}
	if (countnumber == 1)
	{
		printf("only one param is not allowed\n");
		return (0);
	}
	output->start = *head;
	
	return (1);
}

int	main(int argc, char **argv)
{
	t_stack	*head;
	t_stack	*temp;

	head = NULL;
	if (argc <= 2)
	{
		printf("ERROR:add arguments\n");
		return (0);
	}
	if (!parsing(argc, argv, &head))
		printf("\n an Error found , end\n");
	else
	{
		temp = ft_lstlast(head);
		while (head)
		{
			printf("using head :%d\n", head->number);
			head = head->next;
		}
		// using prev to print:
		// printf("------------------\n");
		// while (temp)
		// {
		// 	printf("using prev :%d\n", temp->number);
		// 	temp = temp->prev;
		// }
	}
	return (0);
}

// typedef struct t_stack
// {
// 	int			number;
// 	void		*next;
// 	void		*prev;
// }				t_stack;
