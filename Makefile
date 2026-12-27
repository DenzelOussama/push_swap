# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/12/14 10:23:45 by olgarh            #+#    #+#              #
#    Updated: 2026/12/27 10:17:13 by kbaaalla         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = pushswap.a

CC = cc
CFLAGS = -Wall -Wextra -Werror

SRCS = operations/init.c operations/push.c \
       operations/reverse_rotate.c operations/rotate.c \
       operations/swap.c parsing/ft_lstadd_back.c \
       parsing/ft_bzero.c parsing/ft_lstsize.c \
       parsing/ft_strcmp.c parsing/ft_lstlast.c \
       parsing/ft_newatoi.c parsing/ft_substr.c \
       parsing/ft_lstnew.c parsing/ft_split.c \
       parsing/parsing.c parsing/ft_calloc.c \
       parsing/ft_init.c \
       algorithms/medium/chunk.c \
       algorithms/medium/sort_five.c \
       algorithms/medium/sort_three.c \
       src/sort_back.c \
       disorder/disorder.c disorder/print_bench.c \
       src/utils.c src/ft_change_position.c src/rank.c \
       ft_printf/ft_printf.c ft_printf/ft_putstr.c ft_printf/ft_putnbr.c ft_printf/ft_putfloat.c \
       algorithms/adaptive/adaptive.c \
       algorithms/simple/simple.c algorithms/complex/complex.c


OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	ar rcs $(NAME) $(OBJS)

%.o: %.c push_swap.h
	$(CC) -c $(CFLAGS) $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.SECONDARY: $(OBJS)

.PHONY: all re clean fclean
