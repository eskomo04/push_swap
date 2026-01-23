# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: eskomo <eskomo@student.42.fr>              +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/12/19 00:25:51 by essiakomo         #+#    #+#              #
#    Updated: 2026/01/22 05:21:56 by eskomo           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = push_swap

CC = cc
CFLAGS = -Wall -Wextra -Werror
INCLUDES = -I. -ILibft

LIBFT_DIR = ./libft
LIBFT_A = $(LIBFT_DIR)/libft.a

SRC_DIR = src
OPS_DIR = $(SRC_DIR)/operations
ALGO_DIR = $(SRC_DIR)/sort_algo

SRCS			= \
		$(SRC_DIR)/errors_checker.c \
		$(SRC_DIR)/push_swap.c \
		$(SRC_DIR)/sort_three.c \
		$(SRC_DIR)/stack_init.c \
		$(OPS_DIR)/push.c \
		$(OPS_DIR)/reverse_rotate.c \
		$(OPS_DIR)/rotate.c \
		$(OPS_DIR)/swap.c \
		$(ALGO_DIR)/cost_a_to_b.c \
		$(ALGO_DIR)/cost_b_to_a.c \
		$(ALGO_DIR)/move_a_to_b.c \
		$(ALGO_DIR)/move_b_to_a.c \
		$(ALGO_DIR)/set_metadata.c \
		$(ALGO_DIR)/turk_sort.c

OBJS = $(SRCS:.c=.o)

RM = rm -f

all: $(NAME)

$(LIBFT_A):
	@$(MAKE) -C $(LIBFT_DIR)

$(NAME): $(LIBFT_A) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT_A) -o $(NAME)

%.o: %.c push_swap.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@
clean:
	$(RM) $(OBJS)
	@$(MAKE) -C $(LIBFT_DIR) clean

fclean: clean
	$(RM) $(NAME)
	@$(MAKE) -C $(LIBFT_DIR) fclean
re: fclean all
.PHONY: all clean fclean re