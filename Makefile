NAME = philo

CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread
RM = rm -rf

SRCDIR = srcs
OBJDIR = obj
INCLUDES = includes

SOURCES = main.c \
          parsing.c \
          validation.c \
          init.c \
          utils.c \
          time_utils.c \
          simulation.c \
          simulation_utils.c \
          print_utils.c \
          monitor.c \
          cleanup.c

OBJECTS = $(addprefix $(OBJDIR)/,$(SOURCES:.c=.o))

# Default rule
all: $(NAME)

# Link executable
$(NAME): $(OBJECTS)
	$(CC) $(CFLAGS) $(OBJECTS) -o $(NAME)

# Compile source files to object files
$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(OBJDIR)
	$(CC) $(CFLAGS) -I$(INCLUDES) -c $< -o $@

# Clean object files
clean:
	$(RM) $(OBJDIR)

# Clean everything
fclean: clean
	$(RM) $(NAME)

# Rebuild all
re: fclean all

.PHONY: all clean fclean re
