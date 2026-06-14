CXX		= g++
CXXFLAGS	= -std=c++17 -Wall -Wextra -Werror
CPPFLAGS	= -Iserver/include -Icommon/include -Iai

SERVER_NAME	= zappy_server
GUI_NAME	= zappy_gui
AI_NAME		= zappy_ai

SERVER_SRC	= server/src/main.cpp \
		  server/src/Server.cpp \
		  server/src/config/Config.cpp \
		  server/src/network/Client.cpp \
		  server/src/protocol/Command.cpp \
		  server/src/protocol/CommandParser.cpp \
		  server/src/protocol/CommandQueue.cpp \
		  server/src/protocol/GuiProtocol.cpp \
		  common/src/Socket.cpp \
		  common/src/Buffer.cpp
		  
GUI_SRC    = gui/main.cpp \
          gui/Core.cpp \
          gui/Network.cpp \
          gui/Map.cpp \
		  gui/PlayerManager.cpp \
          gui/Renderer.cpp
          gui/Core.cpp

AI_SRC		= ai/AiProtocol.cpp \
		  ai/main.cpp \
		  ai/AiClient.cpp \
		  ai/SurvivalAi.cpp

SERVER_OBJ	= $(SERVER_SRC:.cpp=.o)
GUI_OBJ		= $(GUI_SRC:.cpp=.o)
AI_OBJ		= $(AI_SRC:.cpp=.o)

all: $(SERVER_NAME) $(GUI_NAME) $(AI_NAME)

$(SERVER_NAME): $(SERVER_OBJ)
	$(CXX) $(CXXFLAGS) $(SERVER_OBJ) -o $(SERVER_NAME)

$(GUI_NAME): $(GUI_OBJ)
	$(CXX) $(CXXFLAGS) $(GUI_OBJ) -o $(GUI_NAME) -lsfml-graphics -lsfml-window -lsfml-system -lsfml-network

$(AI_NAME): $(AI_OBJ)
	$(CXX) $(CXXFLAGS) $(AI_OBJ) -o $(AI_NAME)

%.o: %.cpp
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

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
