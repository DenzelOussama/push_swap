

NAME = libpushswap.a

CC = cc 

CFLAGS = -Wall -Wextra -Werror


SRCS =ft_atoi.c ft_lstlast.c secondtry.c ft_lstadd_back.c ft_lstnew.c ft_strcmp.c ft_split.c ft_substr.c

OBJS = $(SRCS:.c=.o)

all : $(NAME)

$(NAME) : $(OBJS)
	ar rcs $(NAME) $(OBJS)

%.o : %.c libpushswap.h
	$(CC) -c $(CFLAGS) $< -o $@

clean:
	rm -f $(OBJS)

fclean : clean
	rm -f $(NAME)

re : fclean all

.PHONY : all re clean fclean
