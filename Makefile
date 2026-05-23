CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pthread
TARGET   = simulator
SRCS     = main.cpp SharedBus.cpp SPI.cpp I2C.cpp UART.cpp
OBJS     = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

valgrind:
	valgrind --tool=helgrind ./$(TARGET)

.PHONY: all clean valgrind
