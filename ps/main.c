#include "libps.h"
// yo what iv done so far is a small program that takes arguments mn command lines,
//kaykono strings tab3an, kanrdhom integers b atoi,
//fash kaywliw integers kancreati wahd linked list b douk integers,
//kol node fiha value w next, value hiya dak integer w next is next node,
int main(int argc, char **argv)
{
	if (argc<=1)
		return(0);
	int i = 1;
	int comming = 0;
	t_list *head = NULL ;
	t_list *temp ;
	
	while(i < argc)
	{
		temp = ft_lstnew(ft_atoi(argv[i]));
		ft_lstadd_back(&head,temp);
		i++;
	}
	while(head)
	{
		printf("%d\n",head->value);
		head = head->next;
	}
}

// i will create:
// ft_push() katzid node lowl dyal list
// ft_pop() kathyd node lowl dyal list 
