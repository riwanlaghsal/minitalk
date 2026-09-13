# **************************************************************************** #
#                                                                              #
#                                                          :::      ::::::::   #
#    Makefile                                            :+:      :+:    :+:   #
#                                                      +:+ +:+         +:+     #
#    By: rlaghsal <rlaghsal@student.42.fr>           +#+  +:+       +#+        #
#                                                  +#+#+#+#+#+   +#+           #
#    Created: 2026/09/08 19:55:00 by rlaghsal           #+#    #+#             #
#    Updated: 2026/09/08 19:55:00 by rlaghsal          ###   ########.fr       #
#                                                                              #
# **************************************************************************** #

NAME		= philo

CC			= cc
CFLAGS		= -Wall -Wextra -Werror -pthread
RM			= rm -f

SRCS		= main.c \
			  parsing.c \
			  utils.c \
			  init.c \
			  routine.c \
			  monitor.c

OBJS		= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c philo.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
