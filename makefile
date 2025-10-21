CC		= cc
CFLAGS	= -Wall -Wextra -Werror

SERVER	= server
CLIENT	= client

SRCS	= server.c client.c utils.c
OBJS	= $(SRCS:.c=.o)

LIBFT_DIR	= ft_printf
LIBFT		= $(LIBFT_DIR)/libftprintf.a

all: $(SERVER) $(CLIENT)

$(SERVER): server.o utils.o $(LIBFT)
	$(CC) $(CFLAGS) server.o utils.o $(LIBFT) -o $(SERVER)

$(CLIENT): client.o utils.o $(LIBFT)
	$(CC) $(CFLAGS) client.o utils.o $(LIBFT) -o $(CLIENT)

$(LIBFT):
	@make -C $(LIBFT_DIR)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)
	@make -C $(LIBFT_DIR) clean

fclean: clean
	rm -f $(SERVER) $(CLIENT)
	@make -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all clean fclean re