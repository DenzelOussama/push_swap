#include "libpushswap.h"

unsigned int	ft_lstsize(t_stack *lst)
{
	unsigned int	count;

	count = 0;
	while (lst != NULL)
	{
		count++;
		lst = lst->next;
	}
	return (count);
}
