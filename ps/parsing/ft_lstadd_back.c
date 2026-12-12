#include "libpushswap.h"

void	ft_lstadd_back(t_stack **lst, t_stack *new)
{
	if (!lst || !new)
		return ;
	if (*lst == NULL)
	{
		*lst = new;
		return ;
	}
	//this order is important because if we do the opposite, which is  ft_lstlast(*lst)->next = new; first, lstlast will go till the new node which will be an infinite loop
	new->prev = ft_lstlast(*lst);
	ft_lstlast(*lst)->next = new;
	// new->prev = ft_lstlast(*lst);
}
