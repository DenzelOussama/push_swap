# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: olgarh <olgarh@student.1337.ma>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/12/14 10:23:45 by olgarh            #+#    #+#              #
#    Updated: 2026/12/20 17:29:07 by olgarh           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = libpushswap.a

CC = cc 

CFLAGS = -Wall -Wextra -Werror

SRCS =ft_lstadd_back.c ft_bzero.c ft_lstsize.c ft_strcmp.c ft_lstlast.c ft_newatoi.c ft_substr.c ft_lstnew.c ft_split.c parsing.c ft_calloc.c ft_init.c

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
