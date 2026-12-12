#include "libps.h"

// yo what iv done so far is a small program that takes arguments mn command lines,
// kaykono strings tab3an, kanrdhom integers b atoi,
// fash kaywliw integers kancreati wahd linked list b douk integers,
// kol node fiha value w next, value hiya dak integet w next is next node,
int	main(int argc, char **argv)
{
	int		i;
	int		*num;
	int		comming;
	t_list	*head;
	t_list	*temp;

	if (argc <= 1)
		return (0);
	i = 1;
	comming = 0;
	head = NULL;
	// if(ft_dealwithinput(argc,argv))
	// {
	// 	printf("invalid input");
	// 	return(0);
	// }
	while (i < argc)
	{
		*num = ft_atoi(argv[i]);
		temp = ft_lstnew(num);
		ft_lstadd_back(&head, temp);
		i++;
	}
	while (head)
	{
		printf("%d\n", *(int *)(head->content));
		head = head->next;
	}
}

// ft_push() katzid node lowl dyal list
// ft_pop() kathyd node lowl dyal list
// #include <stdio.h>
// #include "libft.h"
// int main(int argc,char **argv)
// {

// 	printf("%zu",ft_strlen(*argv+1));

// }