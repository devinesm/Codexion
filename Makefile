NAME = codexion

CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread
RM = rm -f

SRC_DIR = src
OBJ_DIR = obj
INC_DIR = include

SRCS = main.c \
	parsing.c \
	init.c \
	cleanup.c \
	time.c \
	log.c \
	heap.c \
	heap_utils.c \
	dongle.c \
	coder.c \
	monitor.c \
	state.c \

OBJS = $(addprefix $(OBJ_DIR)/, $(SRCS;.c=.o))
HEADERS = $(INC_DIR)/codexion.h $(INC_DIR)/heap.h

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(HEADERS)
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -I$(INC_DIR) -c $< -o $@

clean:
	$(RM) -r $(OBJ_DIR)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
