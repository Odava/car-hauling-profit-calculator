CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
TARGET = calculator

all:
	$(CXX) $(CXXFLAGS) main.cpp Calculator.cpp -o $(TARGET)

run: all
	./$(TARGET)

clean:
	rm -f $(TARGET)