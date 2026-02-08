NAME        = libminitalk.a
CC          = cc
CFLAGS      = -g3 -Wall -Wextra -Werror -I.

LIBFT_DIR   = ./libft
LIBFT       = $(LIBFT_DIR)/libft.a
FT_PRINTF_DIR = ./libftprintf
FT_PRINTF = $(FT_PRINTF_DIR)/libftprintf.a

SRCS_SERV        = server.c \

SRCS_CLIENT      = client.c \

OBJS_SERV        = $(SRCS_SERV:.c=.o)

OBJS_CLIENT        = $(SRCS_CLIENT:.c=.o)

HEADERS     = minitalk.h

all: $(NAME)

$(LIBFT):
	@make -C $(LIBFT_DIR)

$(FT_PRINTF):
	@make -C $(FT_PRINTF_DIR)

$(NAME): $(OBJS_SERV) $(OBJS_CLIENT) $(LIBFT) $(FT_PRINTF)
		@ar rcs $(NAME) $(OBJS_SERV) $(OBJS_CLIENT)
		$(CC) $(CFLAGS) $(OBJS_SERV) -L$(LIBFT_DIR) -lft -L$(FT_PRINTF_DIR) -lftprintf -L. -lminitalk -o server
		$(CC) $(CFLAGS) $(OBJS_CLIENT) -L$(LIBFT_DIR) -lft -L$(FT_PRINTF_DIR) -lftprintf -L. -lminitalk -o client

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)
	@make -C $(LIBFT_DIR) clean
	@make -C $(FT_PRINTF_DIR) clean

fclean: clean
	rm -f $(NAME)
	@make -C $(LIBFT_DIR) fclean
	@make -C $(FT_PRINTF_DIR) fclean

re: fclean all

.PHONY: all clean fclean re
