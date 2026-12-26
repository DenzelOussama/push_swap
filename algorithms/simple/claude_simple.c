#include "../../push_swap.h"

#define CHUNK 30
int	ft_limit(t_stack *a, int count)
{
	t_stack	*node;
	long	last;
	long	best;

	last = -2147483649;
	while (count--)
	{
		best = 2147483648;
		node = a;
		while (node)
		{
			if (node->n > last && node->n < best)
				best = node->n;
			node = node->next;
		}
		if (best == 2147483648)
			break ;
		last = best;
	}
	return (last);
}

int	ft_near_index(t_stack *a, int limit, int size)
{
	int	i;
	int	first;
	int	last;

	i = 0;
	first = -1;
	last = 0;
	while (a)
	{
		if (a->n <= limit)
		{
			if (first < 0)
				first = i;
			last = i;
		}
		a = a->next;
		i++;
	}
	if (first <= size - last)
		return (first);
	return (last);
}

int	ft_max_index(t_stack *b)
{
	int	i;
	int	max;
	int	index;

	i = 0;
	index = 0;
	max = b->n;
	while (b)
	{
		if (b->n > max)
		{
			max = b->n;
			index = i;
		}
		b = b->next;
		i++;
	}
	return (index);
}

void	ft_move_top(t_container *p, int index, int size, char id)
{
	if (index <= size / 2)
	{
		while (index--)
		{
			if (id == 'a')
				rotate_operation(p, "ra");
			else
				rotate_operation(p, "rb");
		}
		return ;
	}
	while (index++ < size)
	{
		if (id == 'a')
			reverse_rotate_operation(p, "rra");
		else
			reverse_rotate_operation(p, "rrb");
	}
}
static int	ft_checkifsorted(t_stack *a)
{
	while (a->next)
	{
		if (a->n > a->next->n)
			return (0);
		a = a->next;
	}
	return (1);
}

static void	ft_push_back(t_container *p, int size)
{
	while (p->b)
	{
		ft_move_top(p, ft_max_index(p->b), size, 'b');
		push_operation(p, "pa");
		size--;
	}
}

void	simple_algo(t_hold_list **result, t_container **p)
{
	int	size;
	int	low;

	(*p)->a = (*result)->start;
	(*p)->b = NULL;
	size = (*result)->size;
	if (ft_checkifsorted((*p)->a))
		return ;
	while ((*p)->a)
	{
		low = ft_limit((*p)->a, CHUNK / 2);
		ft_move_top(*p, ft_near_index((*p)->a,
				ft_limit((*p)->a, CHUNK), size), size, 'a');
		push_operation(*p, "pb");
		if ((*p)->b->n <= low && (*p)->b->next)
			rotate_operation(*p, "rb");
		size--;
	}
	ft_push_back(*p, (*result)->size);
}
static void	ft_pstk(t_stack *a)
{
	while (a)
	{
		printf("%d ", a->n);
		a = a->next;
	}
}
int	main(int argc, char **argv)
{
	t_hold_list *head;
	t_hold_list *result;
	// t_container container;
	t_container *p;

	p = malloc(sizeof(t_container));
	head = malloc(sizeof(t_hold_list));
	if (!head)
		return (1);
	ft_init(&head);
	result = parsing(argc, argv, &head);
	if (!result)
		printf("Error\n");
	else
	{
		if(!ft_strcmp(result->algo_flag,"--medium"))
		{
			tozero(p);
			p->a = result->start;
			assign_rank(p->a);
			chunk(p,ft_sqrt(result->size));
			sort_back(p);
		}
		else if (!ft_strcmp(result->algo_flag, "--simple"))
		{	
			simple_algo(&result, &p);
		}
		// ft_pstk(p->a);
	}
	return (0);
}