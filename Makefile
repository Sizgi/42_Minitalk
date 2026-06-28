# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: sizgi <sizgi@student.42.fr>                +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/02/19 14:35:53 by sizgi             #+#    #+#              #
#    Updated: 2025/04/09 14:28:29 by sizgi            ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CFLAGS = -Wall -Werror -Wextra

SRC_MT_SV = server_mini_talk.c
SRC_MT_SV_BNS = server_mini_talk_bonus.c

SRC_MT_CL =  client_mini_talk.c
SRC_MT_CL_BNS =  client_mini_talk_bonus.c

LIBFT_DIR = libft
LIBFT = $(LIBFT_DIR)/libft.a

OBJ = $(SRC_MT_SV:.c=.o)
OBJ_BNS = $(SRC_MT_SV_BNS:.c=.o)

OBJ_CL = $(SRC_MT_CL:.c=.o)
OBJ_CL_BNS = $(SRC_MT_CL_BNS:.c=.o)

NAME_SV = server
NAME_SV_BNS = server_bonus

NAME_CL = client
NAME_CL_BNS = client_bonus

RM = rm -f

all: $(NAME_SV) $(NAME_CL)

bonus: $(NAME_SV_BNS) $(NAME_CL_BNS)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

$(NAME_SV): $(OBJ) $(LIBFT)
	cc	$(CFLAGS) $(LDFLAGS) -o $(NAME_SV) $(OBJ) $(LIBFT)

$(NAME_CL): $(OBJ_CL) $(LIBFT)
	cc	$(CFLAGS) $(LDFLAGS) -o $(NAME_CL) $(OBJ_CL) $(LIBFT)
	
$(NAME_SV_BNS): $(OBJ_BNS) $(LIBFT)
	cc	$(CFLAGS) $(LDFLAGS) -o $(NAME_SV_BNS) $(OBJ_BNS) $(LIBFT)

$(NAME_CL_BNS): $(OBJ_CL_BNS) $(LIBFT)
	cc	$(CFLAGS) $(LDFLAGS) -o $(NAME_CL_BNS) $(OBJ_CL_BNS) $(LIBFT)

clean:
	$(MAKE) clean -C $(LIBFT_DIR)
	$(RM) $(OBJ) $(OBJ_CL) $(OBJ_BNS) $(OBJ_CL_BNS)

fclean: clean 
	$(MAKE) fclean -C $(LIBFT_DIR)
	$(RM) $(NAME_SV) $(NAME_CL) $(NAME_SV_BNS) $(NAME_CL_BNS)

re: fclean all

bonus_re: fclean bonus

.PHONY: all clean fclean re bonus bonus_re
