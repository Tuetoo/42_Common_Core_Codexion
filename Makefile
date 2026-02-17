# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: jiezhang <jiezhang@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/01/11 17:35:27 by jiezhang          #+#    #+#              #
#    Updated: 2026/01/26 09:26:31 by jiezhang         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = codexion

CC = cc
CFLAGS = -Wall -Wextra -Werror -g -O0 -pthread -I./coders
RM = rm -f

SRC_DIR	= coders
SRC_FILES = coder.c codexion.c dongle.c heap.c monitor.c scheduler.c scheduler_utils.c utils.c
HEADER = coder.h codexion.h dongle.h heap.h monitor.h scheduler.h utils.h

SRCS = $(addprefix $(SRC_DIR)/, $(SRC_FILES))
OBJS = $(addprefix $(SRC_DIR)/, $(SRC_FILES:.c=.o))
HEADERS = $(addprefix $(SRC_DIR)/, $(HEADER))

all: $(NAME)

$(NAME):$(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)
		
%.o:%.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
