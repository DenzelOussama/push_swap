#include "libpushswap.h"

t_list	*ft_lstnew(int nb)
{
	t_list	*new_node;

	new_node = malloc(sizeof(t_list));
	if (!new_node)
		return (NULL);
	new_node->number = nb;
	new_node->next = NULL;
	new_node->prev = NULL;
	return (new_node);
}
