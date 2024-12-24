NAME = cub3D
CC = cc
FLAGS = -Wall -Wextra -Werror
LMLX = -L./minilibx-linux -lmlx -L/usr/lib/X11 -lXext -lX11 -lm
INCLUDES = -I./includes -I./minilibx-linux
SRCS_DIR = srcs
OBJS_DIR = objs
SRCS =  $(SRCS_DIR)/main.c \
		$(SRCS_DIR)/ft_mlx.c \
		$(SRCS_DIR)/get_next_line/get_next_line_utils.c \
		$(SRCS_DIR)/get_next_line/get_next_line.c \
		$(SRCS_DIR)/parsing/parsing.c \
		$(SRCS_DIR)/parsing/parsing_map.c \
		$(SRCS_DIR)/parsing/parsing_textures.c \
		$(SRCS_DIR)/parsing/parsing_textures_bis.c \
		$(SRCS_DIR)/parsing/parsing_utils_bis.c \
		$(SRCS_DIR)/parsing/parsing_utils.c \
		$(SRCS_DIR)/parsing/parsing_map_close.c \
		$(SRCS_DIR)/utils/clean_utils.c \
		$(SRCS_DIR)/utils/str_utils.c \
		$(SRCS_DIR)/input_bis.c \
		$(SRCS_DIR)/input.c \
		$(SRCS_DIR)/utils/utils.c \
		$(SRCS_DIR)/raycasting_utils.c \
		$(SRCS_DIR)/raycasting.c


OBJS = $(SRCS:$(SRCS_DIR)/%.c=$(OBJS_DIR)/%.o)

all: $(NAME)

$(NAME): $(OBJS) minilibx-linux/libmlx.a
		$(CC) -o $(NAME) $(OBJS) $(LMLX)

$(OBJS_DIR)/%.o: $(SRCS_DIR)/%.c
		@mkdir -p $(OBJS_DIR)
		@mkdir -p $(OBJS_DIR) $(OBJS_DIR)/get_next_line
		@mkdir -p $(OBJS_DIR) $(OBJS_DIR)/utils
		@mkdir -p $(OBJS_DIR) $(OBJS_DIR)/parsing
		$(CC) $(FLAGS) $(INCLUDES) -c $< -o $@

minilibx-linux/libmlx.a:
		$(MAKE) -C minilibx-linux

clean:
		rm -f $(OBJS)
		rm -rf $(OBJS_DIR)
		$(MAKE) -C minilibx-linux clean

fclean: clean
		rm -f $(NAME)
		$(MAKE) -C minilibx-linux clean

re: fclean all

.PHONY: all clean fclean re