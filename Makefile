# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: eel-abed <eel-abed@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/04/27 13:52:24 by eel-abed          #+#    #+#              #
#    Updated: 2025/09/25 22:18:55 by eel-abed         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = cub3D

# Compilateur et flags
CC = cc
CFLAGS = -Wall -Wextra -Werror

# Répertoires
SRC_DIR = src
OBJ_DIR = obj
INC_DIR = include
LIBFT_DIR = lib/LIBFT_WITH_BONUS-master
MLX_DIR = lib/minilibx-linux
GNL_DIR = lib/Get_next_line

SRC = 	src/main.c \
		src/main_utils.c \
		src/main_utils_utils.c \
		src/parsing/parse_map.c \
		src/parsing/parse_map_utils.c \
		src/parsing/parse_map_utils_utils.c \
		src/parsing/parse_map_abu.c \
		src/parsing/parse_map_WESH.c \
		src/parsing/validate_map_utils.c \
		src/parsing/validate_map_utils_utils.c \
		src/parsing/parse_textures.c \
		src/parsing/parse_grid.c \
		src/parsing/parse_grid_utils.c \
		src/parsing/parse_colors.c \
	src/parsing/parse_file.c\
	src/parsing/validate_map.c\
	src/parsing/parsing_utils.c\
	src/raycast/init_graphics.c\
	src/raycast/textures.c\
	src/raycast/raycasting.c\
	src/raycast/rendering.c\
	src/raycast/movement.c\
	lib/Get_next_line/get_next_line.c\
	src/parsing/new.c

OBJ = $(SRC:%.c=$(OBJ_DIR)/%.o)


LIBFT = $(LIBFT_DIR)/libft.a
MLX = $(MLX_DIR)/libmlx.a


INCLUDES = -I$(INC_DIR) -I$(LIBFT_DIR) -I$(MLX_DIR) -I$(GNL_DIR)


LIBS = -L$(LIBFT_DIR) -lft -L$(MLX_DIR) -lmlx -lXext -lX11 -lm


all: $(NAME)

$(NAME): $(LIBFT) $(MLX) $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) $(INCLUDES) $(LIBS) -o $(NAME)
	@echo "$(NAME) created!"

$(OBJ_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(OBJ_DIR)/lib/%.o: lib/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(LIBFT):
	@make -C $(LIBFT_DIR)

$(MLX):
	@make -C $(MLX_DIR)

clean:
	@make -C $(LIBFT_DIR) clean
	@make -C $(MLX_DIR) clean
	@rm -rf $(OBJ_DIR)
	@echo "Object files removed!"

fclean: clean
	@make -C $(LIBFT_DIR) fclean
	@rm -f $(NAME)
	@echo "$(NAME) removed!"

re: fclean all

.PHONY: all clean fclean re
