NAME = philo
	
CC = gcc

CFLAGS = -Wall -Wextra -Werror

SRC = \
	methods.c \
	routine.c \
	utils.c \
	parsing.c \
	utils_2.c\


		
OBJ = $(SRC:.c=.o)

MAIN = main.c

OBJ_MAIN = $(MAIN:.c=.o)

RM = rm -f

INC = philo.h


all : $(NAME) 

$(NAME) : $(OBJ_MAIN) $(OBJ)  $(INC)
	$(CC) $(CFLAGS) $(OBJ) $(OBJ_MAIN) -o $(NAME) -pthread
	$(RM) $(OBJ) $(OBJ_MAIN)

clean:
	$(RM) $(OBJ) $(OBJ_MAIN)

fclean: clean
	$(RM) $(NAME)

re : fclean all

.PHONY : all clean fclean re 

.SECONDARY : $(OBJ) $(OBJ_MAIN)
