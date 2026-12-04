# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: zesarayc <zesarayc@student.42istanbul.c    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/09/02 15:00:00 by zesarayc          #+#    #+#              #
#    Updated: 2026/09/11 21:16:43 by zesarayc         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME        = push_swap
CC          = cc
INC_DIR     = include
SRC_DIR     = src
OBJ_DIR     = obj
CFLAGS      = -Wall -Wextra -Werror -I$(INC_DIR)

SRCS        = $(SRC_DIR)/main.c \
              $(SRC_DIR)/parsing/parse_args.c \
              $(SRC_DIR)/parsing/parse_utils.c \
              $(SRC_DIR)/stack/stack_init.c \
              $(SRC_DIR)/stack/stack_utils.c \
              $(SRC_DIR)/stack/stack_clear.c \
              $(SRC_DIR)/operations/swap.c \
              $(SRC_DIR)/operations/push.c \
              $(SRC_DIR)/operations/rotate.c \
              $(SRC_DIR)/operations/reverse_rotate.c \
              $(SRC_DIR)/sorting/disorder.c \
              $(SRC_DIR)/sorting/sort_small.c \
              $(SRC_DIR)/sorting/selection_sort.c \
              $(SRC_DIR)/sorting/chunk_sort.c \
              $(SRC_DIR)/sorting/radix_sort.c \
              $(SRC_DIR)/utils/ft_atol.c \
              $(SRC_DIR)/utils/ft_fd_utils.c \
              $(SRC_DIR)/utils/ft_isdigit.c \
              $(SRC_DIR)/utils/ft_split.c \
              $(SRC_DIR)/utils/ft_strdup.c \
              $(SRC_DIR)/utils/ft_strlen.c \
              $(SRC_DIR)/utils/ft_substr.c

OBJS        = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRCS))

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(INC_DIR)/push_swap.h
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

bonus: all

.PHONY: all clean fclean re bonus
