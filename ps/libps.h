
#ifndef LIBPS_H
#define LIBPS_H
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
typedef struct s_list{
	int value;
	struct s_list *next;
} t_list;
t_list	*ft_lstnew(int content);
int	ft_atoi(const char *nptr);
void	ft_lstadd_back(t_list **lst, t_list *new);
t_list	*ft_lstlast(t_list *lst);



#endif