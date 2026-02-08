NAME        = libftprintf.a
CC          = cc
CFLAGS      = -Wall -Wextra -Werror -I./includes

SRCS_PATH   = ./srcs

SRCS_FILES  = ft_printf.c \
              ft_print_hexa.c \
              ft_print_ptr.c \
              ft_putstr.c \
              ft_putchar.c \
              ft_putnbr.c \
              ft_print_ui.c 

SRCS        = $(addprefix $(SRCS_PATH)/, $(SRCS_FILES))
OBJS        = $(SRCS:.c=.o)


all: $(NAME)

$(NAME): $(OBJS)
	@ar rcs $(NAME) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	@echo "Suppression des objets..."
	@rm -f $(OBJS)

fclean: clean
	@echo "Suppression de $(NAME)..."
	@rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
