# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/12/15 17:59:48 by kbaaalla          #+#    #+#              #
#    Updated: 2026/12/20 01:07:20 by kbaaalla         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = Operations.a

CC = cc 

CFLAGS = -Wall -Wextra -Werror

SRCS = init.c push.c reverse_rotate.c rotate.c swap.c

OBJS = $(SRCS:.c=.o)

all : $(NAME)

$(NAME) : $(OBJS)
	ar rcs $(NAME) $(OBJS)

%.o : %.c ../push_swap.h 
	$(CC) -c $(CFLAGS) $< -o $@

clean:
	rm -f $(OBJS)

fclean : clean
	rm -f $(NAME)

re : fclean all

.SECONDARY : $(OBJS)

.PHONY : all re clean fclean
