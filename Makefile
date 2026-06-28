CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Werror

SERVER_NAME = zappy_server
GUI_NAME = zappy_gui
AI_NAME = zappy_ai

SERVER_CPPFLAGS = -Iserver/include -Icommon/include
GUI_CPPFLAGS = -Igui/include -Icommon/include
AI_CPPFLAGS = -Iai

AI_SRC		= ai/AiProtocol.cpp \
		  ai/main.cpp \
		  ai/AiClient.cpp \
		  ai/IncantationRules.cpp \
		  ai/TeamMessage.cpp \
		  ai/CoordinationState.cpp \
		  ai/TeamExpansionStrategy.cpp \
		  ai/DemoAi.cpp \
		  ai/SurvivalAi.cpp

SERVER_SRC = \
	server/src/main.cpp \
	server/src/Server.cpp \
	server/src/config/Config.cpp \
	server/src/network/Client.cpp \
	server/src/protocol/Command.cpp \
	server/src/protocol/CommandParser.cpp \
	server/src/protocol/CommandQueue.cpp \
	server/src/protocol/GuiProtocol.cpp \
	server/src/protocol/GuiBroadcaster.cpp \
	server/src/protocol/GuiEvents.cpp \
	server/src/game/AiCommandExecutor.cpp \
	server/src/game/ResourceManager.cpp \
	server/src/game/FoodManager.cpp \
	common/src/Socket.cpp \
	common/src/Buffer.cpp \
	common/src/World.cpp

GUI_SRC = \
	gui/src/main.cpp \
	gui/src/core/Game.cpp \
	gui/src/network/Networkclient.cpp \
	gui/src/controller/GuiControleParser.cpp \
	gui/src/controller/Worldcontroller.cpp \
	gui/src/controller/Playercontroller.cpp \
	common/src/World.cpp \
	gui/src/render/Camera.cpp \
	gui/src/render/render.cpp \
	gui/src/ui/Mainmenu.cpp \
	gui/src/ui/Victoryscreen.cpp

SERVER_OBJ = $(SERVER_SRC:.cpp=.o)
GUI_OBJ = $(GUI_SRC:.cpp=.o)
AI_OBJ = $(AI_SRC:.cpp=.o)

all: $(SERVER_NAME) $(GUI_NAME) $(AI_NAME)

$(SERVER_NAME): $(SERVER_OBJ)
	$(CXX) $(CXXFLAGS) $(SERVER_OBJ) -o $(SERVER_NAME)

$(GUI_NAME): $(GUI_OBJ)
	$(CXX) $(CXXFLAGS) $(GUI_OBJ) -o $(GUI_NAME) -lsfml-graphics -lsfml-window -lsfml-system -lsfml-network -lsfml-audio

$(AI_NAME): $(AI_OBJ)
	$(CXX) $(CXXFLAGS) $(AI_OBJ) -o $(AI_NAME)

server/src/%.o: server/src/%.cpp
	$(CXX) $(SERVER_CPPFLAGS) $(CXXFLAGS) -c $< -o $@

common/src/%.o: common/src/%.cpp
	$(CXX) $(SERVER_CPPFLAGS) $(CXXFLAGS) -c $< -o $@

gui/src/%.o: gui/src/%.cpp
	$(CXX) $(GUI_CPPFLAGS) $(CXXFLAGS) -c $< -o $@

ai/%.o: ai/%.cpp
	$(CXX) $(AI_CPPFLAGS) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(SERVER_OBJ)
	rm -f $(GUI_OBJ)
	rm -f $(AI_OBJ)

fclean: clean
	rm -f $(SERVER_NAME)
	rm -f $(GUI_NAME)
	rm -f $(AI_NAME)
	rm -rf logs/launcher

re: fclean all

.PHONY: all clean fclean re tests_server tests_gui_protocol tests_server_bootstrap tests_server_stability
tests_server:
	./tests/run_server_tests.sh

tests_gui_protocol:
	./tests/test_gui_protocol.sh

tests_server_bootstrap:
	./tests/test_server_bootstrap.sh

tests_server_stability:
	./tests/test_server_stability.sh
