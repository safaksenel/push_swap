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
CFLAGS      = -Wall -Wextra -Werror

SRCS        = main.c \
              parse_args.c \
              parse_utils.c \
              stack_init.c \
              stack_utils.c \
              stack_clear.c \
              ft_atol.c \
              ft_isdigit.c \
              ft_split.c \
              ft_strdup.c \
              ft_strlen.c \
              ft_substr.c \
              swap.c \
              push.c \
              rotate.c \
              reverse_rotate.c \
              disorder.c \
              selection_sort.c \
              chunk_sort.c \
              radix_sort.c \
              sort_small.c \
              ft_fd_utils.c 
              

OBJS        = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c push_swap.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

bonus: all

.PHONY: all clean fclean re bonus
