
#include "../push_swap.h"
#include <stdio.h>
#include <string.h>

typedef int	(*t_operation)(t_container *, char *);

static void	init_stack(t_stack *nodes, int *values, int size)
{
	int	i;

	i = 0;
	while (i < size)
	{
		nodes[i].n = values[i];
		nodes[i].next = &nodes[(i + 1) % size];
		nodes[i].prev = &nodes[(i + size - 1) % size];
		i++;
	}
}

static void	print_stack(char *name, t_stack *stack)
{
	int		i;
	t_stack	*tmp;

	printf("%s: ", name);
	if (!stack)
	{
		printf("EMPTY\n");
		return ;
	}
	tmp = stack;
	i = 0;
	while (i < 10)
	{
		printf("%d ", tmp->n);
		tmp = tmp->next;
		if (tmp == stack)
		{
			printf("\n");
			return ;
		}
		i++;
	}
	printf("BROKEN\n");
}

static int	valid_stack(t_stack *stack)
{
	t_stack	*tmp;
	int		i;

	if (!stack)
		return (1);
	tmp = stack;
	i = 0;
	while (i < 10)
	{
		if (!tmp->next || !tmp->prev)
			return (0);
		if (tmp->next->prev != tmp || tmp->prev->next != tmp)
			return (0);
		tmp = tmp->next;
		if (tmp == stack)
			return (1);
		i++;
	}
	return (0);
}



static int	check_stack(t_stack *stack, char *expected)
{
	char		buffer[256];
	t_stack		*head;
	int			offset;

	if (!stack)
		return (strcmp(expected, "EMPTY") == 0);
	buffer[0] = '\0';
	head = stack;
	offset = 0;
	while (1)
	{
		offset += snprintf(buffer + offset, sizeof(buffer) - offset,
				"%s%d", offset ? " " : "", stack->n);
		stack = stack->next;
		if (stack == head)
			break ;
		if (offset >= (int)sizeof(buffer))
			return (0);
	}
	return (strcmp(buffer, expected) == 0);
}



static void	run_case(char *name, t_operation operation, char *op,
		int *av, int an, int *bv, int bn,
		char *expected_a, char *expected_b, int expected_return)
{
	t_container	stacks;
	t_stack		a[10];
	t_stack		b[10];
	int			result;
	int			valid;

	stacks = (t_container){0};
	if (an)
	{
		init_stack(a, av, an);
		stacks.a = &a[0];
	}
	if (bn)
	{
		init_stack(b, bv, bn);
		stacks.b = &b[0];
	}
	printf("\n========== %s ==========\n", name);
	printf("Operation: %s\n", op);
	result = operation(&stacks, op);
	valid = (result == expected_return
			&& check_stack(stacks.a, expected_a)
			&& check_stack(stacks.b, expected_b)
			&& valid_stack(stacks.a)
			&& valid_stack(stacks.b));
	printf("Expected A: %s\n", expected_a);
	printf("Expected B: %s\n", expected_b);
	printf("Expected return: %d\n", expected_return);
	printf("Actual return: %d\n", result);
	print_stack("Actual A", stacks.a);
	print_stack("Actual B", stacks.b);
	printf("Pointers: %s\n",
		(valid_stack(stacks.a) && valid_stack(stacks.b))
		? "VALID" : "INVALID");
	printf("RESULT: %s\n", valid ? "PASS" : "FAIL");
}

int	main(void)
{
	int	a[] = {1, 2, 3};
	int	b[] = {4, 5, 6};
	int	two_a[] = {1, 2};
	int	two_b[] = {4, 5};
	int	one_a[] = {1};
	int	one_b[] = {4};
	int	dest[] = {9};

	/* ========== SWAP ========== */

	run_case("SA", swap_operation, "sa",
		a, 3, b, 3, "2 1 3", "4 5 6", 1);
	run_case("SB", swap_operation, "sb",
		a, 3, b, 3, "1 2 3", "5 4 6", 1);
	run_case("SS", swap_operation, "ss",
		a, 3, b, 3, "2 1 3", "5 4 6", 1);
	run_case("SA EMPTY", swap_operation, "sa",
		NULL, 0, b, 3, "EMPTY", "4 5 6", 0);
	run_case("SA ONE NODE", swap_operation, "sa",
		one_a, 1, b, 3, "1", "4 5 6", 0);
	run_case("SB ONE NODE", swap_operation, "sb",
		a, 3, one_b, 1, "1 2 3", "4", 0);
	run_case("SS ONE AND TWO", swap_operation, "ss",
		one_a, 1, two_b, 2, "1", "5 4", 1);
	run_case("SS BOTH EMPTY", swap_operation, "ss",
		NULL, 0, NULL, 0, "EMPTY", "EMPTY", 0);

	/* ========== PUSH ========== */

	run_case("PA NORMAL", push_operation, "pa",
		a, 3, b, 3, "4 1 2 3", "5 6", 1);
	run_case("PB NORMAL", push_operation, "pb",
		a, 3, b, 3, "2 3", "1 4 5 6", 1);
	run_case("PA SOURCE EMPTY", push_operation, "pa",
		a, 3, NULL, 0, "1 2 3", "EMPTY", 0);
	run_case("PB SOURCE EMPTY", push_operation, "pb",
		NULL, 0, b, 3, "EMPTY", "4 5 6", 0);
	run_case("PA ONE NODE SOURCE", push_operation, "pa",
		NULL, 0, one_b, 1, "4", "EMPTY", 1);
	run_case("PB ONE NODE SOURCE", push_operation, "pb",
		one_a, 1, NULL, 0, "EMPTY", "1", 1);
	run_case("PA DESTINATION ONE", push_operation, "pa",
		dest, 1, two_b, 2, "4 9", "5", 1);
	run_case("PB DESTINATION ONE", push_operation, "pb",
		two_a, 2, one_b, 1, "2", "1 4", 1);
	run_case("PA BOTH EMPTY", push_operation, "pa",
		NULL, 0, NULL, 0, "EMPTY", "EMPTY", 0);

	/* ========== ROTATE ========== */

	run_case("RA", rotate_operation, "ra",
		a, 3, b, 3, "2 3 1", "4 5 6", 1);
	run_case("RB", rotate_operation, "rb",
		a, 3, b, 3, "1 2 3", "5 6 4", 1);
	run_case("RR", rotate_operation, "rr",
		a, 3, b, 3, "2 3 1", "5 6 4", 1);
	run_case("RA EMPTY", rotate_operation, "ra",
		NULL, 0, b, 3, "EMPTY", "4 5 6", 0);
	run_case("RA ONE NODE", rotate_operation, "ra",
		one_a, 1, b, 3, "1", "4 5 6", 0);
	run_case("RR ONLY A", rotate_operation, "rr",
		two_a, 2, NULL, 0, "2 1", "EMPTY", 1);
	run_case("RR ONLY B", rotate_operation, "rr",
		NULL, 0, two_b, 2, "EMPTY", "5 4", 1);
	run_case("RR BOTH EMPTY", rotate_operation, "rr",
		NULL, 0, NULL, 0, "EMPTY", "EMPTY", 0);

	/* ========== REVERSE ROTATE ========== */

	run_case("RRA", reverse_rotate_operation, "rra",
		a, 3, b, 3, "3 1 2", "4 5 6", 1);
	run_case("RRB", reverse_rotate_operation, "rrb",
		a, 3, b, 3, "1 2 3", "6 4 5", 1);
	run_case("RRR", reverse_rotate_operation, "rrr",
		a, 3, b, 3, "3 1 2", "6 4 5", 1);
	run_case("RRA EMPTY", reverse_rotate_operation, "rra",
		NULL, 0, b, 3, "EMPTY", "4 5 6", 0);
	run_case("RRA ONE NODE", reverse_rotate_operation, "rra",
		one_a, 1, b, 3, "1", "4 5 6", 0);
	run_case("RRR ONLY A", reverse_rotate_operation, "rrr",
		two_a, 2, NULL, 0, "2 1", "EMPTY", 1);
	run_case("RRR ONLY B", reverse_rotate_operation, "rrr",
		NULL, 0, two_b, 2, "EMPTY", "5 4", 1);
	run_case("RRR BOTH EMPTY", reverse_rotate_operation, "rrr",
		NULL, 0, NULL, 0, "EMPTY", "EMPTY", 0);

	/* ========== COMBINED EDGE CASES ========== */

	run_case("SS ONLY B CAN SWAP", swap_operation, "ss",
		NULL, 0, two_b, 2, "EMPTY", "5 4", 1);
	run_case("RR ONE AND TWO", rotate_operation, "rr",
		one_a, 1, two_b, 2, "1", "5 4", 1);
	run_case("RRR ONE AND TWO", reverse_rotate_operation, "rrr",
		one_a, 1, two_b, 2, "1", "5 4", 1);

	/* ========== INVALID OPERATIONS ========== */

	run_case("INVALID SWAP", swap_operation, "invalid",
		a, 3, b, 3, "1 2 3", "4 5 6", 0);
	run_case("INVALID PUSH", push_operation, "invalid",
		a, 3, b, 3, "1 2 3", "4 5 6", 0);
	run_case("INVALID ROTATE", rotate_operation, "invalid",
		a, 3, b, 3, "1 2 3", "4 5 6", 0);
	run_case("INVALID REVERSE ROTATE", reverse_rotate_operation,
		"invalid", a, 3, b, 3, "1 2 3", "4 5 6", 0);

	/* ========== END ========== */

	return (0);
}
