# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/12/14 10:23:45 by olgarh            #+#    #+#              #
#    Updated: 2027/01/01 17:42:57 by kbaaalla         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = push_swap

CC = cc
CFLAGS = -Wall -Wextra -Werror -I.
BONUS_NAME = checker

SRCS = operations/init.c operations/push.c operations/reverse_rotate.c operations/rotate.c operations/swap.c \
       parsing/ft_split.c parsing/ft_libft_fncs.c parsing/ft_libft_fncs2.c parsing/parsing.c parsing/parsing_utils.c \
       algorithms/medium/chunk.c algorithms/medium/sort_five.c algorithms/medium/sort_three.c \
       src/sort_back.c src/utils.c disorder/print_bench.c ft_printf/ft_printf.c ft_printf/printf_utils.c \
       algorithms/adaptive/adaptive.c algorithms/simple/simple.c algorithms/complex/complex.c \
       main.c

BONUS_SRCS =  bonus/helpers/checker_bonus.c bonus/helpers/ft_libft_helpers_bonus.c bonus/helpers/ft_libft_helpers1_bonus.c bonus/parsing/ft_split_bonus.c \
              bonus/main_bonus.c bonus/parsing/parsing_bonus.c bonus/parsing/parsing_utils_bonus.c bonus/GNL/get_next_line.c \
              bonus/GNL/get_next_line_utils.c bonus/operations/rotate_bonus.c bonus/operations/swap_bonus.c \
              bonus/operations/init_bonus.c bonus/operations/push_bonus.c bonus/operations/reverse_rotate_bonus.c

OBJS = $(SRCS:.c=.o)
BONUS_OBJS = $(BONUS_SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)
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