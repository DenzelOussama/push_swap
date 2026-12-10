

NAME = libps.a

CC = cc 

CFLAGS = -Wall -Wextra -Werror


SRCS =ft_atoi2.c ft_lstlast.c ft_push.c ft_lstadd_back.c ft_lstnew.c

OBJS = $(SRCS:.c=.o)

all : $(NAME)

$(NAME) : $(OBJS)
	ar rcs $(NAME) $(OBJS)

%.o : %.c libps.h
	$(CC) -c $(CFLAGS) $< -o $@

clean:
	rm -f $(OBJS)

fclean : clean
	rm -f $(NAME)

re : fclean all

.PHONY : all re clean fclean