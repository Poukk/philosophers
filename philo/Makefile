NAME        = philo
SRC_DIR     = src
INC_DIR     = includes
OBJ_DIR     = obj

SRCS        = main.c \
              init.c \
              philosopher.c \
              monitor.c \
              synchronization.c \
              timing.c \
              output.c \
              cleanup.c \
              utils.c \
              mutex_interface.c \
              routine.c

OBJS        = $(SRCS:%.c=$(OBJ_DIR)/%.o)

CC          = cc
CFLAGS      = -Wall -Wextra -Werror -std=c99
CPPFLAGS    = -I$(INC_DIR)
LDFLAGS     = -pthread
RM          = rm -f

all: $(NAME)

$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)
	@echo "Creating object directory..."

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	@echo "Compiling $<..."
	@$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

$(NAME): $(OBJS)
	@echo "Linking $(NAME)..."
	@$(CC) $(OBJS) $(LDFLAGS) -o $(NAME)
	@echo "$(NAME) created successfully!"

clean:
	@$(RM) -r $(OBJ_DIR)
	@echo "Object files removed"

fclean: clean
	@$(RM) $(NAME)
	@echo "$(NAME) removed"

re: fclean all

.PHONY: all clean fclean re
