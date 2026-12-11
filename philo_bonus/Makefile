NAME = philo_bonus
	
CC = gcc

CFLAGS = -Wall -Wextra -Werror

SRC = \
	actions_bonus.c \
	methods_bonus.c\
	parsing_init_bonus.c\
	utils_2_bonus.c\
	utils_bonus.c\
		
OBJ = $(SRC:.c=.o)

MAIN = philo_bonus.c

OBJ_MAIN = $(MAIN:.c=.o)

RM = rm -f

INC = philo_bonus.h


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
