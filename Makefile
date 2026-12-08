NAME     = libftprintf.a
CC       = cc
CFLAGS   = -Wall -Wextra -Werror
INCLUDES = -Iincludes
AR       = ar rcs
RM       = rm -f
SRCS     = ft_printf.c base_assets.c string_assets.c
OBJS     = $(SRCS:.c=.o)
HEADER   = includes/ft_printf.h

all: $(NAME)

$(NAME): $(OBJS)
	$(AR) $(NAME) $(OBJS)

%.o: %.c $(HEADER)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
