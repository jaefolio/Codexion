NAME		= codexion

CC			= cc
CFLAGS		= -Wall -Wextra -Werror -pthread
INCLUDES	= -Iinclude

HEADER		= include/codexion.h

SRCS		= src/codexion.c \
			  src/parsing/parser.c \
			  src/init/init_hub.c \
			  src/init/init_coders.c \
			  src/init/init_dongles.c \
			  src/init/cleanup.c \
			  src/simulation/threads.c \
			  src/simulation/coder_routine.c \
			  src/simulation/monitor.c \
			  src/dongles/take_dongles.c \
			  src/dongles/dongle_utils.c \
			  src/heap/heap.c \
			  src/heap/heap_utils.c \
			  src/utils/time.c \
			  src/utils/log.c \
			  src/utils/stop.c \
			  src/utils/utils.c

OBJ_DIR		= obj
OBJS		= $(SRCS:src/%.c=$(OBJ_DIR)/%.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

$(OBJ_DIR)/%.o: src/%.c $(HEADER)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re