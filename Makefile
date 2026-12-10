# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: sedemir <sedemir@student.42kocaeli.com.    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/12/15 00:00:00 by                   #+#    #+#              #
#    Updated: 2025/12/15 15:32:43 by sedemir          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = cub3D
NAME_BONUS = cub3D_bonus

CC = cc
CFLAGS = -Wall -Wextra -Werror

MAND_DIR = mandatory
MAND_SRC_DIR = $(MAND_DIR)/src
MAND_INC_DIR = $(MAND_DIR)/includes
MAND_OBJ_DIR = $(MAND_DIR)/obj
MLX_DIR = $(MAND_INC_DIR)/minilibx-linux
LIBFT_DIR = $(MAND_INC_DIR)/libft

BONUS_DIR = bonus
BONUS_SRC_DIR = $(BONUS_DIR)/src
BONUS_INC_DIR = $(BONUS_DIR)/includes
BONUS_OBJ_DIR = $(BONUS_DIR)/obj
BONUS_MLX_DIR = $(BONUS_INC_DIR)/minilibx-linux
BONUS_LIBFT_DIR = $(BONUS_INC_DIR)/libft

LIBFT = $(LIBFT_DIR)/libft.a
BONUS_LIBFT = $(BONUS_LIBFT_DIR)/libft.a
MLX = $(MLX_DIR)/libmlx.a
BONUS_MLX = $(BONUS_MLX_DIR)/libmlx.a

LFLAGS = -lmlx -lXext -lX11 -lm -lz -lft

MAND_IFLAGS = -I$(MAND_INC_DIR) -I$(MLX_DIR) -I$(LIBFT_DIR)

BONUS_IFLAGS = -I$(BONUS_INC_DIR) -I$(BONUS_MLX_DIR) -I$(BONUS_LIBFT_DIR)


MAND_SRCS = $(MAND_SRC_DIR)/clean_and_close.c \
			$(MAND_SRC_DIR)/game.c \
			$(MAND_SRC_DIR)/key_control.c \
			$(MAND_SRC_DIR)/main.c \
			$(MAND_SRC_DIR)/map.c \
			$(MAND_SRC_DIR)/move_player.c \
			$(MAND_SRC_DIR)/player_utils.c \
			$(MAND_SRC_DIR)/raycast_utils.c \
			$(MAND_SRC_DIR)/raycast.c \
			$(MAND_SRC_DIR)/render.c \
			$(MAND_SRC_DIR)/parsing/check_walls.c \
			$(MAND_SRC_DIR)/parsing/parse_color.c \
			$(MAND_SRC_DIR)/parsing/parse_fc_color.c \
			$(MAND_SRC_DIR)/parsing/parse_map.c \
			$(MAND_SRC_DIR)/parsing/parse_texture.c \
			$(MAND_SRC_DIR)/parsing/parse_utils.c \
			$(MAND_SRC_DIR)/parsing/validate_map.c


BONUS_SRCS = $(BONUS_SRC_DIR)/clean_and_close_bonus.c \
			$(BONUS_SRC_DIR)/game_bonus.c \
			$(BONUS_SRC_DIR)/key_control_bonus.c \
			$(BONUS_SRC_DIR)/main_bonus.c \
			$(BONUS_SRC_DIR)/map_bonus.c \
			$(BONUS_SRC_DIR)/minimap_bonus.c \
			$(BONUS_SRC_DIR)/minimap_utils_bonus.c \
			$(BONUS_SRC_DIR)/mouse_handler_bonus.c \
			$(BONUS_SRC_DIR)/move_player_bonus.c \
			$(BONUS_SRC_DIR)/player_utils_bonus.c \
			$(BONUS_SRC_DIR)/raycast_bonus.c \
			$(BONUS_SRC_DIR)/raycast_utils_bonus.c \
			$(BONUS_SRC_DIR)/render_bonus.c \
			$(BONUS_SRC_DIR)/parsing/check_walls_bonus.c \
			$(BONUS_SRC_DIR)/parsing/parse_color_bonus.c \
			$(BONUS_SRC_DIR)/parsing/parse_fc_color_bonus.c \
			$(BONUS_SRC_DIR)/parsing/parse_map_bonus.c \
			$(BONUS_SRC_DIR)/parsing/parse_texture_bonus.c \
			$(BONUS_SRC_DIR)/parsing/parse_utils_bonus.c \
			$(BONUS_SRC_DIR)/parsing/validate_map_bonus.c


MAND_OBJS = $(MAND_SRCS:$(MAND_SRC_DIR)/%.c=$(MAND_OBJ_DIR)/%.o)
BONUS_OBJS = $(BONUS_SRCS:$(BONUS_SRC_DIR)/%.c=$(BONUS_OBJ_DIR)/%.o)

GREEN = \033[0;32m
BLUE = \033[0;34m
RESET = \033[0m

all: $(NAME)

$(NAME): $(LIBFT) $(MLX) $(MAND_OBJ_DIR) $(MAND_OBJS)
	@echo "$(BLUE)Linking $(NAME)...$(RESET)"
	@$(CC) $(CFLAGS) $(MAND_OBJS) -o $(NAME) -L$(LIBFT_DIR) -L$(MLX_DIR) $(LFLAGS)
	@echo "$(GREEN)✅ $(NAME) compiled successfully!$(RESET)"

bonus: $(NAME_BONUS)

$(NAME_BONUS): $(BONUS_LIBFT) $(BONUS_MLX) $(BONUS_OBJ_DIR) $(BONUS_OBJS)
	@echo "$(BLUE)Linking $(NAME_BONUS)...$(RESET)"
	@$(CC) $(CFLAGS) $(BONUS_OBJS) -o $(NAME_BONUS) -L$(BONUS_LIBFT_DIR) -L$(BONUS_MLX_DIR) $(LFLAGS)
	@echo "$(GREEN)✅ $(NAME_BONUS) compiled successfully!$(RESET)"

$(MAND_OBJ_DIR)/%.o: $(MAND_SRC_DIR)/%.c
	@mkdir -p $(@D)
	@$(CC) $(CFLAGS) $(MAND_IFLAGS) -c $< -o $@

$(BONUS_OBJ_DIR)/%.o: $(BONUS_SRC_DIR)/%.c
	@mkdir -p $(@D)
	@$(CC) $(CFLAGS) $(BONUS_IFLAGS) -c $< -o $@

$(MAND_OBJ_DIR):
	@mkdir -p $(MAND_OBJ_DIR)
	@mkdir -p $(MAND_OBJ_DIR)/parsing

$(BONUS_OBJ_DIR):
	@mkdir -p $(BONUS_OBJ_DIR)
	@mkdir -p $(BONUS_OBJ_DIR)/parsing

$(LIBFT):
	@echo "$(BLUE)Building libft...$(RESET)"
	@make -C $(LIBFT_DIR) > /dev/null 2>&1
	@echo "$(GREEN)✅ libft built.$(RESET)"

$(MLX):
	@echo "$(BLUE)Building MiniLibX...$(RESET)"
	@make -C $(MLX_DIR) > /dev/null 2>&1
	@echo "$(GREEN)✅ MiniLibX built.$(RESET)"

$(BONUS_LIBFT):
	@echo "$(BLUE)Building libft (bonus)...$(RESET)"
	@make -C $(BONUS_LIBFT_DIR) > /dev/null 2>&1
	@echo "$(GREEN)✅ libft (bonus) built.$(RESET)"

$(BONUS_MLX):
	@echo "$(BLUE)Building MiniLibX (bonus)...$(RESET)"
	@make -C $(BONUS_MLX_DIR) > /dev/null 2>&1
	@echo "$(GREEN)✅ MiniLibX (bonus) built.$(RESET)"

clean:
	@echo "$(BLUE)Cleaning object files...$(RESET)"
	@rm -rf $(MAND_OBJ_DIR)
	@rm -rf $(BONUS_OBJ_DIR)
	@make clean -C $(LIBFT_DIR) > /dev/null 2>&1
	@make clean -C $(MLX_DIR) > /dev/null 2>&1
	@make clean -C $(BONUS_LIBFT_DIR) > /dev/null 2>&1
	@make clean -C $(BONUS_MLX_DIR) > /dev/null 2>&1
	@echo "$(GREEN)🧹 Object files cleaned.$(RESET)"

fclean: clean
	@echo "$(BLUE)Full clean...$(RESET)"
	@rm -f $(NAME)
	@rm -f $(NAME_BONUS)
	@make fclean -C $(LIBFT_DIR) > /dev/null 2>&1
	@make fclean -C $(BONUS_LIBFT_DIR) > /dev/null 2>&1
	@echo "$(GREEN)🧼 Full clean completed.$(RESET)"

re: fclean all

.PHONY: all bonus clean fclean re
