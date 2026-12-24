# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: donghank <donghank@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/07/12 23:26:15 by donghank          #+#    #+#              #
#    Updated: 2024/08/20 16:39:18 by donghank         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# Compiler
NAME = so_long

SRCS = srcs/main.c srcs/map_read.c srcs/map_check.c srcs/map_path.c \
	srcs/render.c srcs/events.c
OBJS = $(SRCS:srcs/%.c=objs/%.o)

CC = cc
CFLAGS = -Wall -Wextra -Werror -Iincludes -Ilibft

LIBFT = libft/libft.a

ifeq ($(shell uname -s), Darwin)
	MLX_DIR = mlx_mac
	MLX_FLAGS = -framework OpenGL -framework AppKit
else
	MLX_DIR = mlx_linux
	MLX_FLAGS = -lXext -lX11
endif
MLX = $(MLX_DIR)/libmlx.a

all: $(NAME)

$(NAME): $(LIBFT) $(MLX) $(OBJS)
	$(CC) $(OBJS) $(LIBFT) $(MLX) $(MLX_FLAGS) -o $(NAME)

objs/%.o: srcs/%.c includes/so_long.h
	@mkdir -p objs
	$(CC) $(CFLAGS) -c $< -o $@

$(LIBFT):
	$(MAKE) -C libft

$(MLX):
	$(MAKE) -C $(MLX_DIR)

clean:
	rm -rf objs
	$(MAKE) -C libft clean
	$(MAKE) -C $(MLX_DIR) clean

fclean: clean
	rm -f $(NAME)
	$(MAKE) -C libft fclean

re: fclean all

.PHONY: all clean fclean re
