NAME	= codexion

CC		= cc
CFLAGS	= -Wall -Wextra -Werror -Iinclude -pthread

SRCS	= src/main.c src/init.c src/heap.c src/utils.c src/state.c src/dongle.c src/routine.c
OBJS	= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

tsan:
	$(CC) $(CFLAGS) -fsanitize=thread $(SRCS) -o $(NAME)_tsan

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME) $(NAME)_tsan

re: fclean all

.PHONY: all clean fclean re tsan
