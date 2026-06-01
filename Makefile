CXX		= g++
CXXFLAGS	= -std=c++17 -Wall -Wextra -Werror

SERVER_NAME	= zappy_server
GUI_NAME	= zappy_gui
AI_NAME		= zappy_ai

SERVER_SRC	= server/Server.cpp \
		  common/Socket.cpp

GUI_SRC		= gui/main.cpp \
			  gui/Core.cpp \
		  common/Socket.cpp

AI_SRC		= ai/AiProtocol.cpp \
		  common/Socket.cpp

SERVER_OBJ	= $(SERVER_SRC:.cpp=.o)
GUI_OBJ		= $(GUI_SRC:.cpp=.o)
AI_OBJ		= $(AI_SRC:.cpp=.o)

GUI_LIBS	= -lsfml-graphics -lsfml-window -lsfml-system

all: $(SERVER_NAME) $(GUI_NAME) $(AI_NAME)

$(SERVER_NAME): $(SERVER_OBJ)
	$(CXX) $(CXXFLAGS) $(SERVER_OBJ) -o $(SERVER_NAME)

$(GUI_NAME): $(GUI_OBJ)
	$(CXX) $(CXXFLAGS) $(GUI_OBJ) -o $(GUI_NAME) $(GUI_LIBS)

$(AI_NAME): $(AI_OBJ)
	$(CXX) $(CXXFLAGS) $(AI_OBJ) -o $(AI_NAME)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(SERVER_OBJ)
	rm -f $(GUI_OBJ)
	rm -f $(AI_OBJ)

fclean: clean
	rm -f $(SERVER_NAME)
	rm -f $(GUI_NAME)
	rm -f $(AI_NAME)

re: fclean all

.PHONY: all clean fclean re