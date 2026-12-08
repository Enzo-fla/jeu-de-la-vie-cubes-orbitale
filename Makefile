CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
LDLIBS = -lsfml-graphics -lsfml-window -lsfml-system

SRCS = $(wildcard src/*.cpp)
OBJS = $(SRCS:.cpp=.o)

GUI_SRCS = src/GuiRunner.cpp src/GridRenderer.cpp src/Grid3DRenderer.cpp src/SfmlCompat.cpp src/UiStyle.cpp src/Button.cpp src/Slider.cpp src/Label.cpp src/UserInterface.cpp
CORE_SRCS = $(filter-out $(GUI_SRCS),$(SRCS))

jeu_de_la_vie: $(OBJS)
	$(CXX) $(OBJS) -o $@ $(LDLIBS)

console: $(CORE_SRCS)
	$(CXX) $(CXXFLAGS) -DNO_GUI $(CORE_SRCS) -o jeu_de_la_vie

%.o: %.cpp $(wildcard src/*.h)
	$(CXX) $(CXXFLAGS) -c $< -o $@

test: jeu_de_la_vie
	./jeu_de_la_vie --test

clean:
	rm -f src/*.o jeu_de_la_vie jeu_de_la_vie.exe
	rm -rf *_out
