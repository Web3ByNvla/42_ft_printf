NAME = libftprintf.a
CC = cc
CFLAGS = -Wall -Wextra -Werror
AR = ar
ARFLAGS = rcs
LIBFT_DIR = ../../Libft_novella/Libft_novella
LIBFT = $(LIBFT_DIR)/libft.a

SRCS = ft_printf.c parser.c
OBJS = $(SRCS:.c=.o)
TEST_NAME = test_parser
TEST_ARGS ?= "%d"
INCLUDES = -Iincludes -I$(LIBFT_DIR)

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT)
	cp $(LIBFT) $(NAME)
	$(AR) $(ARFLAGS) $(NAME) $(OBJS)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

$(TEST_NAME): ft_printf.c parser.c $(LIBFT)
	$(CC) $(CFLAGS) $(INCLUDES) ft_printf.c parser.c $(LIBFT) -o $@

test: $(TEST_NAME)
	./$(TEST_NAME) $(TEST_ARGS)

%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME) $(TEST_NAME)

re: fclean all

.PHONY: all clean fclean re test
