# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/12/14 10:23:45 by olgarh            #+#    #+#              #
#    Updated: 2026/12/28 18:59:15 by kbaaalla         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = pushswap.a

CC = cc
CFLAGS = -Wall -Wextra -Werror
BONUS_NAME = checker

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

BONUS_SRCS =  bonus/main.c bonus/checker.c  bonus/checker_execute.c bonus/checker_utils.c \
              bonus/ft_strlen.c bonus/ft_split.c bonus/ft_lstsize.c bonus/ft_substr.c bonus/ft_calloc.c \
              bonus/ft_atoi.c bonus/ft_strcmp.c bonus/ft_lstadd_back.c bonus/ft_lstlast.c bonus/ft_lstnew.c \
              bonus/GNL/get_next_line.c bonus/GNL/get_next_line_utils.c \
              bonus/operations/init.c bonus/operations/push.c bonus/operations/reverse_rotate.c \
              bonus/operations/rotate.c bonus/operations/swap.c       
              

OBJS = $(SRCS:.c=.o)
BONUS_OBJS = $(BONUS_SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	ar rcs $(NAME) $(OBJS)

%.o: %.c push_swap.h
	$(CC) -c $(CFLAGS) $< -o $@

bonus: $(BONUS_NAME)

$(BONUS_NAME): $(BONUS_OBJS)
	$(CC) $(CFLAGS) $(BONUS_OBJS) -o $(BONUS_NAME)

bonus/%.o: bonus/%.c bonus/push_swap_bonus.h
	$(CC) $(CFLAGS) -c $< -o $@

bonus/GNL/%.o: bonus/GNL/%.c bonus/GNL/get_next_line.h
	$(CC) $(CFLAGS) -c $< -o $@
clean:
	rm -f $(OBJS) $(BONUS_OBJS)

fclean: clean
	rm -f $(NAME) $(BONUS_NAME)

re: fclean all

.SECONDARY: $(OBJS)

.PHONY: all re clean fclean bonus
