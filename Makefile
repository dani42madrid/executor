# Executable name
NAME := pipex

CC := cc
CFLAGS := -Wall -Wextra -Werror -I. # Corrected include path

# Source files
SRC := \
	error_handling.c pipex.c splitting.c utils.c

OBJ := $(SRC:%.c=%.o)

# Libft variables
LIBFT_DIR := libft
LIBFT := $(LIBFT_DIR)/libft.a

# Default rule: compile pipex
all: $(LIBFT) $(NAME)

# Compile pipex
$(NAME): $(OBJ) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJ) $(LIBFT) -o $(NAME)

# Compile libft
$(LIBFT):
	make -C $(LIBFT_DIR)

# Compile .c files into .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean object files
clean:
	rm -f $(OBJ)
	make -C $(LIBFT_DIR) clean

# Full clean (removes executable + libft objects)
fclean: clean
	rm -f $(NAME)
	make -C $(LIBFT_DIR) fclean

# Recompile everything
re: fclean all

# Avoid issues if there are files named 'clean' or 'fclean'
.PHONY: all clean fclean re $(LIBFT)
