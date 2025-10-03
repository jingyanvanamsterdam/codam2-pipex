NAME = pipex
#dir
LIBFT_DIR = libft
SRC_DIR = src
OBJ_DIR := obj

SRC = $(addprefix $(SRC_DIR)/, free_func.c init_var.c exiting.c helper_func.c pipe.c)
OBJ = $(SRC:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

#Flags
FLAGS = -Werror -Wextra -Wall
FSAN = -fsanitize=address

#files
LIBFT = $(LIBFT_DIR)/libft.a
PIPEXLIB = $(OBJ_DIR)/pipex.a

MAIN = $(SRC_DIR)/main.c
MAIN_OBJ = $(MAIN:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
MAIN_BONUS = $(SRC_DIR)/main_bonus.c
BONUS_OBJ = $(MAIN_BONUS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

ifdef BONUS_BUILD
	PIPEX_OBJ := $(BONUS_OBJ)
else
	PIPEX_OBJ := $(MAIN_OBJ)
endif

HEADERS := -Iinclude -I$(LIBFT_DIR)

all: buildlib $(NAME)

buildlib:
	git submodule update --init --recursive
	$(MAKE) -C $(LIBFT_DIR)

$(NAME): $(PIPEX_OBJ) $(PIPEXLIB)
	cc $(HEADERS) $(FLAGS) $(PIPEX_OBJ) $(PIPEXLIB) $(LIBFT) -o $@

$(PIPEXLIB): $(OBJ)
	ar rcs $(PIPEXLIB) $(OBJ)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	cc $(FLAGS) $(HEADERS) -c $< -o $@

bonus: buildlib
	$(MAKE) BONUS_BUILD=1 $(NAME)

clean:
	@$(MAKE) -s -C $(LIBFT_DIR) clean
	rm -f $(MAIN_OBJ)
	rm -f $(BONUS_OBJ)
	rm -f $(OBJ)

fclean: clean
	@$(MAKE) -s -C $(LIBFT_DIR) fclean
	rm -f $(PIPEXLIB)
	@rmdir $(OBJ_DIR)
	rm -f $(NAME)

re: fclean all

rebonus: fclean bonus

fsan: buildlib $(OBJ)
	cc $(FLAGS) $(FSAN) $(OBJ) $(LIBFT) -o $(NAME)

.PHONY: all buildlib bonus clean fclean fsan re rebonus