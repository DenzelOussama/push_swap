
#include "../../push_swap.h"

static int	reverse_rotate(t_stack **stacks)
{
	t_stack	*new_last;
	t_stack	*last;

	if (!stacks || !*stacks || (*stacks)->next == NULL)
		return (0);
	last = *stacks;
	while (last->next != NULL)
		last = last->next;
	new_last = last->prev;
	new_last->next = NULL;
	(*stacks)->prev = last;
	last->next = *stacks;
	last->prev = NULL;
	*stacks = last;
	return (1);
}

static int	reverse_rotate_both(t_container *stacks)
{
	int	a;
	int	b;

	a = reverse_rotate(&stacks->a);
	b = reverse_rotate(&stacks->b);
	if (!a && !b)
		return (0);
	stacks->operation.rrr++;
	// write(1, "rrr\n", 4);
	return (1);
}

int	reverse_rotate_operation(t_container *stacks, char *op)
{
	if (!stacks || !op)
		return (0);
	if (ft_strncmp(op, "rra", 4) == 0)
	{
		if (reverse_rotate(&stacks->a))
		{
			stacks->operation.rra++;
			// write(1, "rra\n", 4);
			return (1);
		}
	}
	if (ft_strncmp(op, "rrb", 4) == 0)
	{
		if (reverse_rotate(&stacks->b))
		{
			stacks->operation.rrb++;
			// write(1, "rrb\n", 4);
			return (1);
		}
	}
	if (ft_strncmp(op, "rrr", 4) == 0)
		return (reverse_rotate_both(stacks));
	return (0);
}

void	ft_print_stack(t_stack *a)
{
	while (a)
	{
		printf("number: %d\n", a->n);
		a = a->next;
		// if(a)
		//     printf("-> ");
	}
}
t_stack	*ft_find_min(t_stack *a)
{
	int		min;
	t_stack	*output;

	min = 2147483647;
	while (a)
	{
		if (a->n <= min)
		{
			output = a;
			min = a->n;
		}
		a = a->next;
	}
	return (output);
}
int	main(int argc, char **argv)
{
	t_hold_list *head;
	t_hold_list *result;
	t_container *p;
	int many_indexes;
	int sizef;
	t_stack *min_ptr;
	head = malloc(sizeof(t_hold_list));
	p = malloc(sizeof(t_container));
	if (!head)
		return (1);
	ft_init(&head);
	result = parsing(argc, argv, &head);
	if (!result)
		printf("Error\n");
	else
	{
		p->a = result->start;
		p->b = NULL;
		many_indexes = result->size;
		sizef = result->size;
		printf("stack before sorting:\n");
		ft_print_stack(p->a);
		printf("\n\n");
		printf("stack after sorting:\n");
		while (many_indexes)
		{
			min_ptr = ft_find_min(p->a);
			printf("min: %d\n", min_ptr->n);
			while (min_ptr->position != 0)
			{
				if (min_ptr->position >= sizef / 2)
				{
					reverse_rotate_operation(p, "rra");
					if (min_ptr->position == sizef - 1)
					{
						reverse_rotate_operation(p, "rra");
						min_ptr->position = 0;
					}
					else
						min_ptr->position = (min_ptr->position + 1);
				}
				else
				{
					rotate_operation(p, "ra");
					min_ptr->position = (min_ptr->position - 1);
				}
			}
			push_operation(p, "pb");
			printf("\nstackb:\n");
			ft_print_stack(p->b);
			printf("\n");
			many_indexes--;
		}
		// reverse_rotate_operation(p,"rra");
		// ft_print_stack(p->a);
		// printf("\nstack b after push:\n");
		// push_operation(p, "pb");
		// ft_print_stack(p->b);
		// algo_simple(result, p);
	}
	return (0);
}