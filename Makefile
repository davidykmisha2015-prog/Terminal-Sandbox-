CXX = g++
CXXFLAGS = -Wall -O2 -I src/map -I src/Physics
LIBS = -lncurses

TARGET = game
SRCS = src/game/game.cpp src/map/map.cpp src/Physics/Physics.cpp
OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS) $(LIBS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f src/game/*.o src/map/*.o src/Physics/*.o $(TARGET)
