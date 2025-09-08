
PINK = \033[38;5;205m
RESET = \033[0m
BOLD = \033[1m

NAME = philo

CC = gcc
CFLAGS = -Wall -Wextra -Werror -pthread #-fsanitize=thread
RM = rm -f

SRCS_DIR = srcs/
OBJS_DIR = objs/
INCS_DIR = includes/

SRCS = main.c init.c utils.c utils2.c simulation.c philo_actions.c monitor.c
OBJS = $(SRCS:%.c=$(OBJS_DIR)%.o)
INCS = -I$(INCS_DIR)

all: $(NAME)

$(OBJS_DIR)%.o: $(SRCS_DIR)%.c
	@mkdir -p $(OBJS_DIR)
	$(CC) $(CFLAGS) $(INCS) -c $< -o $@

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)
	@echo ""
	@echo "$(PINK)$(BOLD)    ✨ 🎉 $(NAME) created successfully! 🎉 ✨$(RESET)"
	@echo ""

clean:
	$(RM) -r $(OBJS_DIR)
	@echo "$(PINK)🧹 Objects removed$(RESET)"

fclean: clean
	$(RM) $(NAME)
	@echo "$(PINK)🗑️  $(NAME) removed$(RESET)"

re: fclean all

.PHONY: all clean fclean re