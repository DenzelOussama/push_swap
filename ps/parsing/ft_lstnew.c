#include "libpushswap.h"

t_stack	*ft_lstnew(int nb)
{
	t_stack	*new_node;

	new_node = malloc(sizeof(t_stack));
	if (!new_node)
		return (NULL);
	new_node->number = nb;
	new_node->next = NULL;
	new_node->prev = NULL;
	return (new_node);
}
