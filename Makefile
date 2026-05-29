##
## EPITECH PROJECT, 2025
## G-AIA-500-NCE-5-1-gomoku-8
## File description:
## Makefile
##

NAME = pbrain-gomoku-ai

CXX = g++
CXXFLAGS = -Wall -Wextra -Werror -O3 -std=c++17 -I include

SRC_DIR = src
OBJ_DIR = obj

SRCS = $(SRC_DIR)/main.cpp \
       $(SRC_DIR)/core/Board.cpp \
       $(SRC_DIR)/ai/Evaluator.cpp \
       $(SRC_DIR)/ai/MinimaxSearch.cpp \
       $(SRC_DIR)/protocol/PiskvorkProtocol.cpp

OBJS = $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(SRCS))

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(NAME) $(OBJS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re