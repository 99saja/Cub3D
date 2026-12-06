NAME        = cub3D
CC          = cc
CFLAGS      = -Wall -Wextra -Werror
LIBFT_DIR   = ./Libft
LIBFT       = $(LIBFT_DIR)/libft.a
INC_DIR     = ./include
INCLUDES    = -I $(INC_DIR) -I $(LIBFT_DIR) -I $(MLX_DIR)
RM          = rm -rf

OBJ_DIR     = obj/
            
SRCS        = src/main.c \
			  src/errors.c\
			  src/raycasting.c \
			  src/render_wall.c \
              src/init_mlx.c \
              src/cleanup.c \
			  src/movement/player_move.c \
			  src/movement/rotate.c \
			  src/movement/directions.c \
              src/parsing_validation/ps_main.c \
              src/parsing_validation/ps_identifier.c \
              src/parsing_validation/ps_color_texture.c \
              src/parsing_validation/ps_map.c \
              src/parsing_validation/ps_validation.c\
			  src/parsing_validation/ps_utils.c \
			  src/parsing_validation/ps_utils2.c \
			  src/parsing_validation/ps_split.c

OBJS        = $(SRCS:%.c=$(OBJ_DIR)%.o)

MLX_DIR     = mlx
MLX         = $(MLX_DIR)/libmlx.a
MLX_FLAGS	= -lX11 -lXext -lm


# 🎀 Aesthetic Palette
PINK_BABY   = \033[38;2;255;192;203m
PINK_PASTEL = \033[38;2;255;182;193m
PINK_HOT    = \033[38;2;255;105;180m
PINK_DEEP   = \033[38;2;255;20;147m
PINK_MEDIUM = \033[38;2;255;140;170m
RESET       = \033[0m

# 🛠️ Rules
all: $(LIBFT) $(MLX) $(NAME)

$(LIBFT):
	@echo "$(PINK_BABY)🛠️  Compiling Libft...$(RESET)"
	@$(MAKE) -s -C $(LIBFT_DIR)

$(MLX):
	@echo "$(PINK_BABY)🛠️  Compiling mlx...$(RESET)"
	@$(MAKE) -s -C $(MLX_DIR)

$(NAME): $(OBJS) $(LIBFT) $(MLX)
	@$(CC) $(CFLAGS) $(OBJS) $(LIBFT) $(MLX) $(INCLUDES) $(MLX_FLAGS) -o $(NAME)
	@echo "$(PINK_HOT)🌸 $(NAME) is compiled and ready! 🌸$(RESET)"

$(OBJ_DIR)%.o: %.c
	@mkdir -p $(dir $@)
	@echo "$(PINK_BABY)🎀 Compiling:$(RESET) $(PINK_HOT)[✓]$(RESET) $(PINK_PASTEL)$<$(RESET)"
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	@$(RM) $(OBJ_DIR)
	@$(MAKE) -s -C $(LIBFT_DIR) clean
	@echo "$(PINK_MEDIUM)🧹 Objects and directory cleaned!$(RESET)"

fclean: clean
	@$(RM) $(NAME)
	@$(MAKE) -s -C $(LIBFT_DIR) fclean
	@echo "$(PINK_DEEP)💥 Everything deleted!$(RESET)"

re: fclean all

.PHONY: all clean fclean re
